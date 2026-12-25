# Node B

Node B watches **Road B**, which is not directly visible to Driver A. It monitors approaching vehicles using sensors and sends its detection results to Node A.

## Parts

| Part | Quantity |
|---|---:|
| ESP32 DevKit | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| IR sensor module | 1 |
| Resistors (1 kΩ and 2 kΩ) | 1 each |
| Breadboard, jumper wires, USB cable and power bank | 1 set |

## Wiring

| Component pin | ESP32 pin | Note |
|---|---|---|
| HC-SR04 VCC | 5V / VIN | 5 V supply |
| HC-SR04 GND | GND | Common ground |
| HC-SR04 TRIG | GPIO 5 | Trigger signal |
| HC-SR04 ECHO | GPIO 18 | Through voltage divider |
| IR VCC | 3V3 | Do not connect to 5 V |
| IR GND | GND | |
| IR OUT | GPIO 19 | LOW = object detected |

**Important:** Do not connect ECHO directly to GPIO 18. The HC-SR04 outputs 5 V, while the ESP32 GPIO operates at 3.3 V.

Use the following voltage divider:

```text
HC-SR04 ECHO
      |
    1 kΩ
      |
      +---------- GPIO 18
      |
    2 kΩ
      |
     GND
```

GPIO 25, 26 and 27 remain available for optional buzzer, green LED and red LED connections.

## What it does

Every 50 ms, Node B:

1. Reads distance and IR sensor values.
2. Estimates vehicle speed and arrival time using successive distance readings.
3. Receives the latest message from Node A.
4. Determines the warning status for Road B.
5. Sends its detection result to Node A.

Node B displays its status through the Serial Monitor at **115200 baud**.

## Quick test

Keep the first 120 cm of Road B clear during startup.

| Do this | Expected output in Node B's Serial Monitor |
|---|---|
| Start Node B | `[B] watching 120 cm of road` |
| Power Node A as well | `link=OK` |
| Cover Node B's IR sensor | `ir=1`, `car=1` |
| Move a card towards the ultrasonic sensor | `dist` decreases as the card approaches |
| Remove the object | `ir=0`, `car=0` once the detection clears |

When an object is detected, Node A should display both warning LEDs steadily, according to the configured warning logic.

After testing, Node B can operate independently using a power bank without requiring a laptop.

## Problems

| Problem | Check |
|---|---|
| `link=LOST` | Node A is powered on, `UNIT_ID` is `'A'`, and both nodes use the same `USE_BLE` value |
| Lines start with `[A]` | Change `UNIT_ID` to `'B'` and upload again |
| `dist` is always `-1` | Check TRIG, ECHO, voltage divider and HC-SR04 5 V supply |
| `ir=1` with nothing detected | Adjust the IR module's sensitivity using its onboard potentiometer |
| `watching` shows much less than 120 cm | Clear the sensor's detection area and press EN/reset |

## Configuration

| Parameter | Expected value |
|---|---|
| Node identifier | `B` |
| Road monitored | Road B |
| Communication mode | BLE (same setting as Node A) |
| Serial baud rate | 115200 |
| Sensor polling interval | 50 ms |
| Initial clear-road distance | 120 cm |
| IR detection logic | LOW = detected |
| Ultrasonic trigger pin | GPIO 5 |
| Ultrasonic echo pin | GPIO 18 |
| IR output pin | GPIO 19 |

