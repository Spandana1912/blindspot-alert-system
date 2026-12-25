// ROADSIDE UNIT - upload to BOTH roadside ESP32s.
// board: UNIT_ID 'B'.  
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define UNIT_ID  'B'     // <-- 'A' or 'B'
#define WET_ROAD 0       // 0 = dry road, 1 = wet road (earlier warning). Set on unit A; B follows it

// ---------- PINS ----------
const int PIN_TRIG   = 5;          // ultrasonic TRIG
const int PIN_ECHO   = 18;         // ultrasonic ECHO, through the resistor divider
const int PIN_IR     = 19;         // IR sensor OUT
const int PIN_GREEN  = 26;
const int PIN_RED    = 27;
const int PIN_BUZZER = 25;         // fine to leave unconnected
const int IR_DETECTED = LOW;       // most IR modules go LOW when they see something
// Lights:  green = safe            both steady = car coming from the other side
//          red + beeping = danger  both blinking = no link to the other board
//          red/green alternating = both boards have the same UNIT_ID

//LOGIC-BEGIN
const float    MAX_RANGE  = 120;   // cm of road the sensor watches
const float    NEAR_CM    = 25;    // closer than this = car is at the bend
const float    FAR_START  = 30;    // a real approach must start farther than this
const float    T_DRY = 4.0, T_WET = 4.7;   // required warning time, seconds
const uint32_t LINK_TIMEOUT = 500; // ms without a message = link lost
const uint32_t HOLD_MS = 1500;     // keep "car present" after it enters the bend
const float    NO_TTA = 999;
enum State : uint8_t { GREEN = 0, YELLOW = 1, RED = 2 };

struct Tracker {
  static const int N = 8;
  float d[N]; uint32_t t[N];
  int n = 0, miss = 0, jump = 0;
  bool approach = false, everApproach = false, present = false;
  uint32_t holdUntil = 0, lastApproach = 0;
  float dist = 0, speed = 0, tta = NO_TTA;
  float range = MAX_RANGE;      // shortened at start-up if a wall is in view

  void push(float cm, uint32_t now) {
    if (n == 0)   // new track: ignore cars that appear already at the bend (leaving)
      approach = cm > FAR_START || (everApproach && now - lastApproach < 1000);
    if (n == N) { for (int i = 1; i < N; i++) { d[i-1] = d[i]; t[i-1] = t[i]; } n--; }
    d[n] = cm; t[n] = now; n++;
  }
  // slope of a straight line through the last readings = speed (positive = coming closer)
  float slope() {
    if (n < 4) return 0;
    float mt = 0, md = 0, a = 0, b = 0;
    for (int i = 0; i < n; i++) { mt += (t[i]-t[0]) / 1000.0f; md += d[i]; }
    mt /= n; md /= n;
    for (int i = 0; i < n; i++) {
      float x = (t[i]-t[0]) / 1000.0f - mt; a += x * (d[i]-md); b += x * x;
    }
    return b > 0 ? -a / b : 0;
  }
  void update(float cm, uint32_t now) {
    bool ok = cm >= 2 && cm <= range;
    if (ok && n > 0 && fabsf(cm - d[n-1]) > 10) {      // sudden jump: probably a bad echo
      if (++jump < 3) ok = false; else { n = 0; jump = 0; }
    } else if (ok) jump = 0;

    if (ok) {
      miss = 0; push(cm, now);
      dist = cm; speed = slope(); tta = NO_TTA;
      if (!approach) present = false;
      else if (cm <= NEAR_CM) { present = true; tta = 0; holdUntil = now + HOLD_MS; }
      else if (speed < -5) present = false;            // driving away
      else { present = true; if (speed > 3) tta = cm / speed; }
      if (present) { everApproach = true; lastApproach = now; }
    } else if (++miss > 4) {                           // car no longer seen
      n = 0; speed = 0;
      present = (int32_t)(holdUntil - now) > 0;
      tta = present ? 0 : NO_TTA;
    }
  }
  // IR sensor sees something: a car is at the bend right now
  void atBend(uint32_t now) {
    present = true; tta = 0; holdUntil = now + HOLD_MS;
    everApproach = true; lastApproach = now;
  }
};

State decide(bool minePresent, float mineTTA, bool peerPresent, float peerTTA,
             bool linkOK, bool wet) {
  if (!linkOK) return YELLOW;                          // never a false green
  float need = wet ? T_WET : T_DRY;
  if (minePresent && peerPresent && mineTTA < need && peerTTA < need) return RED;
  return peerPresent ? YELLOW : GREEN;
}
//LOGIC-END

struct __attribute__((packed)) Packet {
  uint8_t magic; char id; uint8_t present, wet, state; uint32_t seq;
  float dist, speed, tta;
};
const uint8_t MAGIC = 0xB5;
const uint8_t BROADCAST[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};

Tracker car;
Packet peer = {};
uint32_t peerAt = 0;
bool gotPeer = false;
volatile uint32_t sameIdAt = 0;          // last time a board with MY id was heard
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

void handlePacket(const uint8_t *data, int len) {
  if (len != (int)sizeof(Packet)) return;
  Packet p; memcpy(&p, data, sizeof p);
  if (p.magic != MAGIC) return;
  if (p.id == UNIT_ID) { sameIdAt = millis(); return; }
  portENTER_CRITICAL(&mux); peer = p; peerAt = millis(); gotPeer = true; portEXIT_CRITICAL(&mux);
}
#if ESP_ARDUINO_VERSION_MAJOR >= 3
void onReceive(const esp_now_recv_info_t *, const uint8_t *data, int len) { handlePacket(data, len); }
#else
void onReceive(const uint8_t *, const uint8_t *data, int len) { handlePacket(data, len); }
#endif

float readDistanceCm() {          // returns -1 when nothing is seen
  digitalWrite(PIN_TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  unsigned long us = pulseIn(PIN_ECHO, HIGH, 10000);
  return us == 0 ? -1 : us * 0.0343f / 2;
}

void showState(uint8_t s) {
  digitalWrite(PIN_GREEN, s == GREEN || s == YELLOW);   // caution = both LEDs on
  digitalWrite(PIN_RED,   s == RED   || s == YELLOW);
}

// Looks at the empty road for 1.5 s and ignores any wall or object already there.
void learnEmptyRoad() {
  float v[30]; int n = 0;
  for (int i = 0; i < 30; i++) {
    float cm = readDistanceCm();
    if (cm >= 2 && cm <= MAX_RANGE + 10) {             // insert in sorted order
      int k = n++; while (k > 0 && v[k-1] > cm) { v[k] = v[k-1]; k--; } v[k] = cm;
    }
    delay(50);
  }
  if (n >= 10 && v[n/2] - 10 < MAX_RANGE) car.range = v[n/2] - 10;
  Serial.printf("[%c] watching %.0f cm of road\n", UNIT_ID, car.range);
  if (car.range < 50) Serial.println("WARNING: something is too close to the ultrasonic sensor. Clear it and press EN/reset.");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT); digitalWrite(PIN_BUZZER, LOW);
  pinMode(PIN_GREEN, OUTPUT); pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_IR, INPUT_PULLUP);
  for (int s = 0; s < 3; s++) { showState(s); delay(400); }   // self-test: green, both, red
  pinMode(PIN_TRIG, OUTPUT); pinMode(PIN_ECHO, INPUT);
  learnEmptyRoad();                                     // keep the road clear at power-on
  WiFi.mode(WIFI_STA);
  esp_wifi_set_ps(WIFI_PS_NONE);                        // keep the radio always listening
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) { Serial.println("ESP-NOW failed"); showState(YELLOW); while (1) delay(100); }
  esp_now_register_recv_cb(onReceive);
  esp_now_peer_info_t info = {};
  memcpy(info.peer_addr, BROADCAST, 6);
  info.channel = 1; info.ifidx = WIFI_IF_STA; info.encrypt = false;
  esp_now_add_peer(&info);
}

void loop() {
  static uint32_t next = 0, seq = 0;
  static State shown = YELLOW;
  digitalWrite(PIN_BUZZER, shown == RED && (millis() / 120) % 2 == 0);   // fast beeps on red
  if ((int32_t)(millis() - next) < 0) return;
  next = millis() + 50;                                 // about 20 cycles per second

  float cm = readDistanceCm();
  car.update(cm, millis());
  bool ir = digitalRead(PIN_IR) == IR_DETECTED;
  static int irCount = 0;
  irCount = ir ? irCount + 1 : 0;
  if (irCount >= 3) car.atBend(millis());               // 3 readings in a row, so no false blips

  portENTER_CRITICAL(&mux); Packet p = peer; uint32_t at = peerAt; bool got = gotPeer; portEXIT_CRITICAL(&mux);
  bool linkOK = got && (int32_t)(millis() - at) < (int32_t)LINK_TIMEOUT;
  bool wet = UNIT_ID == 'A' ? WET_ROAD : (linkOK && p.wet);
  State s = decide(car.present, car.tta, p.present, p.tta, linkOK, wet);
  static int redCount = 0;                              // red must last 3 cycles (0.15 s)
  redCount = s == RED ? redCount + 1 : 0;
  if (s == RED && redCount < 3) s = YELLOW;

  uint32_t dup = sameIdAt;
  bool sameId = dup != 0 && (int32_t)(millis() - dup) < 1000;
  bool blink = (millis() / 250) % 2;
  if (sameId)       { digitalWrite(PIN_GREEN, blink); digitalWrite(PIN_RED, !blink); }
  else if (!linkOK) { digitalWrite(PIN_GREEN, blink); digitalWrite(PIN_RED, blink); }
  else showState(s);
  shown = s;

  Packet out = {};
  out.magic = MAGIC; out.id = UNIT_ID; out.present = car.present; out.wet = wet;
  out.state = s; out.seq = seq++; out.dist = car.dist; out.speed = car.speed; out.tta = car.tta;
  esp_now_send(BROADCAST, (uint8_t *)&out, sizeof out);

  if (seq % 4 == 0) {
    if (sameId) Serial.println("ERROR: both boards have the same UNIT_ID. Set one to 'A' and the other to 'B'.");
    const char *names[] = {"GREEN", "CAUTION", "RED"};
    Serial.printf("[%c] raw=%.0fcm ir=%d car=%d speed=%.0fcm/s arrival=%.1fs | other car=%d arrival=%.1fs link=%s road=%s -> %s\n",
      UNIT_ID, cm, (int)ir, (int)car.present, car.speed, car.tta, (int)p.present, p.tta,
      linkOK ? "OK" : "LOST", wet ? "WET" : "DRY", names[s]);
  }
}
