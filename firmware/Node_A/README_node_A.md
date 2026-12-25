# NODE A

Node A monitors **Road A** and provides warnings to the driver approaching the blind turn from Road A. It detects approaching vehicles, communicates with Node B by wireless, and alerts the driver using LEDs and a buzzer.

The wireless link is **ESP-NOW** by default (`USE_BLE 0` in `config.h`). Bluetooth Low Energy (BLE) can be used instead by setting `USE_BLE` to `1` on both nodes.

## 1. Components Required

| Component | Quantity |
|---|---:|
| ESP32 DevKit | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| IR obstacle detection sensor module | 1 |
| Red LED | 1 |
| Green LED | 1 |
| Active 5V buzzer | 1 |
| BC547 NPN transistor | 1 |
| 220Ω resistors | 2 |
| 1kΩ resistors | 2 |
| 2kΩ resistor | 1 |
| 10kΩ resistor (optional) | 1 |
| Breadboard | 1 |
| Jumper wires | As required |
| USB cable | 1 |
| USB power bank | 1 |

**Additional notes:**
- The two 1kΩ resistors are used separately: one for the ultrasonic voltage divider and one for the transistor base.
- The 10kΩ resistor is optional and can be connected between the BC547 base and emitter to keep the buzzer switched off during startup.
- The buzzer must be a suitable 5V active buzzer.
- The BC547 transistor pin arrangement must be checked against its datasheet before wiring.

## 2. Circuit Connections

### A. HC-SR04 Ultrasonic Sensor

| HC-SR04 pin | ESP32 connection |
|---|---|
| VCC | VIN / 5V |
| GND | GND |
| TRIG | GPIO 5 |
| ECHO | GPIO 18 through voltage divider |

**Important: Ultrasonic ECHO voltage divider**

The HC-SR04 ECHO pin can produce a 5V signal, while ESP32 GPIO pins are designed for 3.3V logic.

Connect the resistors as follows:

1. Connect HC-SR04 ECHO to one end of a 1kΩ resistor.
2. Connect the other end of the 1kΩ resistor to GPIO 18.
3. From the GPIO 18 junction, connect a 2kΩ resistor to GND.

This reduces the ECHO voltage to approximately 3.3V.

**Never connect ECHO directly to GPIO 18.**

### B. IR Obstacle Detection Sensor

| IR sensor pin | ESP32 connection |
|---|---|
| VCC | 3V3 |
| GND | GND |
| OUT | GPIO 19 |

The IR module provides a digital output.

- LOW (0) = Object detected.
- HIGH (1) = No object detected.

The actual detection response should be tested before integrating the sensor into the complete system.

### C. Green and Red LEDs

| LED connection | ESP32 connection |
|---|---|
| Green LED longer leg (+) | GPIO 26 through 220Ω resistor |
| Green LED shorter leg (−) | GND |
| Red LED longer leg (+) | GPIO 27 through 220Ω resistor |
| Red LED shorter leg (−) | GND |

Each LED must have its own 220Ω current-limiting resistor.

### D. Buzzer with BC547 Transistor

The BC547 transistor is used as a switching driver so that the ESP32 GPIO pin does not directly drive the 5V buzzer.

| Component pin | Connection |
|---|---|
| BC547 Base | GPIO 25 through 1kΩ resistor |
| BC547 Emitter | GND |
| BC547 Collector | Buzzer negative (−) |
| Buzzer positive (+) | VIN / 5V |
| Optional 10kΩ resistor | Between BC547 base and emitter |

**Buzzer connection explanation:**

- GPIO 25 controls the transistor through the 1kΩ resistor.
- When GPIO 25 goes HIGH, the transistor switches ON.
- Current flows through the buzzer and transistor to GND, producing sound.
- When GPIO 25 goes LOW, the transistor switches OFF and the buzzer stops.

Check the BC547's actual base, collector and emitter pin arrangement before connecting it. Do not assume all transistor packages have the same leg order.

If the buzzer is an inductive type rather than a piezoelectric active buzzer, an appropriately rated flyback diode may also be required.

## 3. Power Supply

Node A is powered using a USB power bank.

1. Connect the power bank to the ESP32 using its USB cable.
2. The ESP32 provides 3.3V for the IR sensor.
3. The ESP32 VIN/5V pin supplies the HC-SR04 and the 5V buzzer.
4. Connect all component GND connections to the ESP32 GND.

All components connected to Node A must share a common ground.

## 4. Working of Node A

Node A continuously monitors Road A and communicates with Node B.

The program performs the following operations:

1. Reads the distance from the HC-SR04 ultrasonic sensor.
2. Reads the digital output from the IR sensor.
3. Processes successive distance measurements to estimate the movement and speed of an approaching object, using the last 8 readings (one every 50 ms).
4. Estimates the vehicle's arrival time using its distance and estimated speed.
5. Receives the latest vehicle information from Node B by wireless.
6. Compares the arrival-time information from both roads.
7. Determines the appropriate warning condition.
8. Controls the green LED, red LED and buzzer.
9. Sends Node A's vehicle information to Node B.

The program ignores sudden jumps in distance, needs 3 IR detections in a row, and shows red only after the danger condition has lasted 3 cycles (0.15 s).

**Note:** An ultrasonic sensor measures distance, not speed directly. Speed must be estimated using multiple distance measurements taken over time. If the vehicle is stationary or measurements are unreliable, no arrival time is calculated.

## 5. Warning Indications

| Indicator | Meaning |
|---|---|
| Green LED ON | No conflicting vehicle detected; safe according to available sensor information |
| Green + Red LEDs ON steadily | Caution: vehicle detected on Road B, but no danger predicted |
| Red LED ON + Buzzer ON | Danger: both vehicles are at the bend, or will reach it within the warning time (4.0 s dry, 4.7 s wet) |
| Green + Red LEDs blinking | No message from Node B for 0.5 s (1 s with BLE) |

A car detected by the IR sensor counts as already at the bend (arrival time 0), so two cars at the two IR sensors always give red.

## 6. Software Setup and Upload Instructions

### Required software

- Arduino IDE
- ESP32 board package (**esp32 by Espressif Systems**, from Boards Manager)

No extra libraries are needed. The BLE library comes with the ESP32 board package.

### Required source files

Create a folder named `roadside_unit` and place these four files inside it:

1. `roadside_unit.ino`
2. `config.h`
3. `collision_prediction.h`
4. `ble_communication.h`

The folder must have the same name as the `.ino` file. The three `.h` files should appear as tabs in Arduino IDE.

### Uploading Node A

1. Connect Node A's ESP32 to the computer using a USB cable.
2. Open `roadside_unit.ino` in Arduino IDE.
3. In `roadside_unit.ino`, set the unit identifier:

   ```cpp
   #define UNIT_ID  'A'
   ```

4. In `config.h`, check the wireless setting. It must be the same on both nodes:

   ```cpp
   #define USE_BLE 0    // 0 = ESP-NOW, 1 = BLE
   ```

5. In `config.h`, set the road condition: `0` for dry, `1` for wet.

   ```cpp
   #define WET_ROAD 0
   ```

   Set this on Node A only. Node A sends it to Node B, which follows it automatically.

6. Select **ESP32 Dev Module** under Tools → Board.
7. Select the correct COM port under Tools → Port.
8. Click Verify to compile the program.
9. Click Upload to upload the program to Node A.

If "Sketch too big" appears with `USE_BLE 1`, choose **Tools → Partition Scheme → Huge APP**.

Node B uses the same files with `UNIT_ID 'B'`. See `README_node_B.md`.

## 7. Quick Testing Procedure

Before testing, make sure both nodes have been programmed with the same version of the code. Keep the first 120 cm of both roads clear for about 2 seconds after power-on, because each node learns the empty road when it starts.

| Test | Expected Node A behaviour |
|---|---|
| Power Node A only | Both LEDs blink to indicate that Node B is not connected |
| Power Node B as well | Green LED ON if both roads are clear |
| Place an object in front of Node B's IR sensor | Caution indication: green and red LEDs ON steadily |
| Place objects in front of both IR sensors | Red LED ON and buzzer beeping |
| Place an object only in front of Node A's IR sensor | Green LED ON |

For live readings, open the Serial Monitor at **115200** baud. Lines from this node start with `[A]`, and `link=OK` means Node B is connected.

## 8. Troubleshooting

| Problem | Possible solution |
|---|---|
| Both LEDs keep blinking | Check Node B power, `UNIT_ID 'B'`, the same `USE_BLE` value and the same code version on both nodes |
| Both LEDs stay ON | Something is in front of Node B's sensors; clear the road or adjust its IR module |
| One LED does not glow | Check LED polarity, GPIO connection and 220Ω resistor |
| Buzzer does not produce sound | Check buzzer polarity, BC547 pin arrangement, base resistor and 5V supply |
| Ultrasonic sensor gives incorrect readings | Check TRIG, ECHO and voltage-divider connections |
| IR sensor does not detect objects | Adjust its potentiometer and verify the sensor output independently |
| No link when `USE_BLE` is 1 | Check that `USE_BLE` and `BLE_SERVICE_UUID` in `config.h` are the same on both nodes |

## 9. Final Node A Summary

Node A acts as the monitoring and alert unit for Road A. It uses an ultrasonic sensor and an IR sensor to detect vehicles, an ESP32 to process the sensor information, and a wireless link (ESP-NOW by default) to communicate with Node B. Based on the estimated collision risk, it provides visual and audible warnings through two LEDs and a buzzer.

The system is designed to help drivers approaching blind turns become aware of potentially conflicting vehicles approaching from the other road.