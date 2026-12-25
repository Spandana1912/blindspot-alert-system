// Roadside unit: upload to both boards, one as 'A' and the other as 'B'
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define UNIT_ID  'A'     // 'A' or 'B'
#define WET_ROAD 0       // 1 = wet road, earlier warning (set on A only)

const int PIN_TRIG = 5, PIN_ECHO = 18, PIN_IR = 19;
const int PIN_GREEN = 26, PIN_RED = 27, PIN_BUZZER = 25;

const float    MAX_RANGE = 120;            // cm
const float    NEAR_CM = 25;               // closer than this = at the bend
const float    FAR_START = 30;             // a new car must first appear beyond this
const float    T_DRY = 4.0, T_WET = 4.7;   // warning time in seconds
const uint32_t LINK_TIMEOUT = 500;         // ms
const uint32_t HOLD_MS = 1500;             // remember a car at the bend for this long
const float    NO_TTA = 999;               // no arrival time known
enum State : uint8_t { GREEN, YELLOW, RED };

struct Tracker {
  static const int N = 8;
  float d[N]; uint32_t t[N];
  int n = 0, miss = 0, jump = 0;
  bool approach = false, everApproach = false, present = false;
  uint32_t holdUntil = 0, lastApproach = 0;
  float speed = 0, tta = NO_TTA, range = MAX_RANGE;

  void push(float cm, uint32_t now) {
    if (n == 0) approach = cm > FAR_START || (everApproach && now - lastApproach < 1000);
    if (n == N) {
      for (int i = 1; i < N; i++) { d[i-1] = d[i]; t[i-1] = t[i]; }
      n--;
    }
    d[n] = cm; t[n] = now; n++;
  }

  // Speed in cm/s from the last 8 readings (positive = coming closer)
  float slope() {
    if (n < 4) return 0;
    float mt = 0, md = 0, a = 0, b = 0;
    for (int i = 0; i < n; i++) { mt += (t[i]-t[0]) / 1000.0f; md += d[i]; }
    mt /= n; md /= n;
    for (int i = 0; i < n; i++) {
      float x = (t[i]-t[0]) / 1000.0f - mt;
      a += x * (d[i]-md); b += x * x;
    }
    return b > 0 ? -a / b : 0;
  }

  void update(float cm, uint32_t now) {
    bool ok = cm >= 2 && cm <= range;
    if (ok && n > 0 && fabsf(cm - d[n-1]) > 10) {   // sudden jump = bad reading
      if (++jump < 3) ok = false; else { n = 0; jump = 0; }
    } else if (ok) jump = 0;

    if (ok) {
      miss = 0; push(cm, now);
      speed = slope(); tta = NO_TTA;
      if (!approach) present = false;
      else if (cm <= NEAR_CM) { present = true; tta = 0; holdUntil = now + HOLD_MS; }
      else if (speed < -5) present = false;         // driving away
      else { present = true; if (speed > 3) tta = cm / speed; }
      if (present) { everApproach = true; lastApproach = now; }
    } else if (++miss > 4) {                        // car no longer seen
      n = 0; speed = 0;
      present = (int32_t)(holdUntil - now) > 0;
      tta = present ? 0 : NO_TTA;
    }
  }

  void atBend(uint32_t now) {                       // called when the IR sensor detects a car
    present = true; tta = 0; holdUntil = now + HOLD_MS;
    everApproach = true; lastApproach = now;
  }
};

State decide(bool minePresent, float mineTTA, bool peerPresent, float peerTTA,
             bool linkOK, bool wet) {
  if (!linkOK) return YELLOW;
  float need = wet ? T_WET : T_DRY;
  if (minePresent && peerPresent && mineTTA < need && peerTTA < need) return RED;
  return peerPresent ? YELLOW : GREEN;
}

struct __attribute__((packed)) Packet {             // same in portable_unit.ino
  uint8_t magic; char id; uint8_t present, wet, state; float tta;
};
const uint8_t MAGIC = 0xB6;
const uint8_t BROADCAST[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};

Tracker car;
Packet peer = {};
uint32_t peerAt = 0;
bool gotPeer = false;
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

void handlePacket(const uint8_t *data, int len) {
  if (len != (int)sizeof(Packet)) return;
  Packet p; memcpy(&p, data, sizeof p);
  if (p.magic != MAGIC || p.id == UNIT_ID) return;
  portENTER_CRITICAL(&mux); peer = p; peerAt = millis(); gotPeer = true; portEXIT_CRITICAL(&mux);
}
#if ESP_ARDUINO_VERSION_MAJOR >= 3                  // works with old and new ESP32 packages
void onReceive(const esp_now_recv_info_t *, const uint8_t *data, int len) { handlePacket(data, len); }
#else
void onReceive(const uint8_t *, const uint8_t *data, int len) { handlePacket(data, len); }
#endif

float readDistanceCm() {                            // -1 = nothing seen
  digitalWrite(PIN_TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  unsigned long us = pulseIn(PIN_ECHO, HIGH, 10000);
  return us == 0 ? -1 : us * 0.0343f / 2;
}

void setLeds(bool green, bool red) {
  digitalWrite(PIN_GREEN, green);
  digitalWrite(PIN_RED, red);
}

// Ignore walls already in view at power-on (keep the road clear)
void learnEmptyRoad() {
  float v[30]; int n = 0;
  for (int i = 0; i < 30; i++) {
    float cm = readDistanceCm();
    if (cm >= 2 && cm <= MAX_RANGE + 10) {
      int k = n++;
      while (k > 0 && v[k-1] > cm) { v[k] = v[k-1]; k--; }
      v[k] = cm;
    }
    delay(50);
  }
  if (n >= 10 && v[n/2] - 10 < MAX_RANGE) car.range = v[n/2] - 10;
  Serial.printf("[%c] watching %.0f cm of road\n", UNIT_ID, car.range);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);  pinMode(PIN_ECHO, INPUT);  pinMode(PIN_IR, INPUT_PULLUP);
  pinMode(PIN_GREEN, OUTPUT); pinMode(PIN_RED, OUTPUT);  pinMode(PIN_BUZZER, OUTPUT);
  learnEmptyRoad();

  WiFi.mode(WIFI_STA);
  esp_wifi_set_ps(WIFI_PS_NONE);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) { Serial.println("ESP-NOW failed"); while (1) delay(100); }
  esp_now_register_recv_cb(onReceive);
  esp_now_peer_info_t info = {};
  memcpy(info.peer_addr, BROADCAST, 6);
  info.channel = 1; info.ifidx = WIFI_IF_STA;
  esp_now_add_peer(&info);
}

void loop() {
  static uint32_t next = 0;
  static int irCount = 0, redCount = 0, prints = 0;
  static State s = YELLOW;

  digitalWrite(PIN_BUZZER, s == RED && (millis() / 120) % 2 == 0);
  if ((int32_t)(millis() - next) < 0) return;
  next = millis() + 50;

  // 1. Read the sensors
  float cm = readDistanceCm();
  car.update(cm, millis());
  bool ir = digitalRead(PIN_IR) == LOW;             // LOW = object detected
  irCount = ir ? irCount + 1 : 0;
  if (irCount >= 3) car.atBend(millis());

  // 2. Get the other board's latest message
  portENTER_CRITICAL(&mux); Packet p = peer; uint32_t at = peerAt; bool got = gotPeer; portEXIT_CRITICAL(&mux);
  bool linkOK = got && (int32_t)(millis() - at) < (int32_t)LINK_TIMEOUT;

  // 3. Decide (red must last 3 cycles)
  bool wet = UNIT_ID == 'A' ? WET_ROAD : (linkOK && p.wet);
  s = decide(car.present, car.tta, p.present, p.tta, linkOK, wet);
  redCount = s == RED ? redCount + 1 : 0;
  if (s == RED && redCount < 3) s = YELLOW;

  // 4. Lights: green = safe, both = caution, red = danger, both blinking = no link
  bool blink = (millis() / 250) % 2;
  if (!linkOK) setLeds(blink, blink);
  else setLeds(s != RED, s != GREEN);

  // 5. Send my status
  Packet out = { MAGIC, UNIT_ID, car.present, wet, s, car.tta };
  esp_now_send(BROADCAST, (uint8_t *)&out, sizeof out);

  if (++prints % 4 == 0) {
    const char *names[] = {"GREEN", "CAUTION", "RED"};
    Serial.printf("[%c] dist=%.0fcm ir=%d car=%d speed=%.0f arrival=%.1fs | other car=%d arrival=%.1fs link=%s -> %s\n",
      UNIT_ID, cm, ir, car.present, car.speed, car.tta, p.present, p.tta, linkOK ? "OK" : "LOST", names[s]);
  }
}