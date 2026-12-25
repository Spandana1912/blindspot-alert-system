# Project Overview

**Project:** Adaptive Portable Blindspot Alert Device for All Types of Vehicles (Invisible Danger Detector)
**Theme:** Safer speeds on rural roads and highways
**Team:** _add names here_  **Mentor:** _add name here_

## 1. The problem

At hairpin bends, blind corners and hidden side roads, a hill, wall or parked vehicle blocks the view. Drivers see each other only when it may be too late to stop.

At 40 km/h on a dry road, a driver needs about 44 metres to stop: 27.8 m while reacting (2.5 s) and 16.6 m while braking. On a wet road this grows to about 53 m. The working is in `references.md`.

Mirrors and warning boards do not detect vehicles. They cannot tell a driver that someone is coming at this moment.

## 2. Our solution

Two small ESP32 units stand at the bend, one for each road. Each unit watches its own road, works out when a vehicle will reach the bend, and shares this with the other unit by wireless. The driver gets a light and sound warning before the other vehicle can be seen.

All decisions are made on the units themselves (edge computing). No internet or cloud server is needed.

## 3. Objectives

| No. | Objective | Status |
|---|---|---|
| 1 | Detect a vehicle approaching a blind bend | Built |
| 2 | Estimate its speed and arrival time | Built |
| 3 | Share the information between two units by wireless | Built |
| 4 | Warn the driver when both vehicles will reach the bend together | Built for road A |
| 5 | Warn earlier on a wet road | Built, set by hand |
| 6 | Show caution when the wireless link is lost | Built |
| 7 | Give the warning on a portable unit inside the vehicle | Planned |

"Built" means that the hardware or code exists. Joint testing on the real boards is still to be recorded in `test-results.md` and `integration_test.md`.

## 4. How it works

1. **Sense:** the ultrasonic sensor measures distance about 20 times a second. The IR sensor confirms a vehicle at the bend.
2. **Predict:** speed comes from the last 8 distance readings. Arrival time = distance ÷ speed.
3. **Share:** each unit sends its arrival time to the other one.
4. **Decide:** both arrival times are compared with the warning time, 4.0 s for a dry road and 4.7 s for a wet road.
5. **Warn:** node A shows the result.

| Lights on node A | Buzzer | Meaning |
|---|---|---|
| Green | Off | Safe |
| Green + red, steady | Off | Caution: a vehicle is on road B |
| Red | Beeping | Danger: both vehicles are at the bend or will reach it within the warning time |
| Green + red, blinking | Off | No link to node B |

## 5. Hardware

| Unit | Main parts | Role |
|---|---|---|
| Node A | ESP32, HC-SR04, IR sensor, 2 LEDs, buzzer | Watches road A and warns driver A |
| Node B | ESP32, HC-SR04, IR sensor | Watches road B, the hidden road |

The prototype costs about ₹2,000, including the table model. Some prices are estimates. See `component-list.md`.

## 6. Software

| File | Role |
|---|---|
| `roadside_unit.ino` | Main program for both nodes |
| `config.h` | Pins and settings |
| `collision_prediction.h` | Speed, arrival time and warning decision |
| `ble_communication.h` | Optional Bluetooth LE link |

The wireless link is ESP-NOW by default. Bluetooth LE can be selected with `USE_BLE` in `config.h`, but it has not been tested on the boards.

The warning uses clear rules and calculations, not machine learning. This makes each decision fast and easy to explain.

## 7. What is new in this project

- **Adaptive warning time:** it is based on stopping distance, so a wet road gets an earlier warning.
- **Low cost:** simple sensors instead of LiDAR or cameras.
- **Fail-safe behaviour:** when messages stop, the driver sees a blinking caution and not a steady green.
- **No equipment needed in the other vehicle:** the units watch the road, so any vehicle can be detected.

## 8. Results so far

| Check | Result |
|---|---|
| Complete firmware of both nodes, computer simulation | All 16 integration tests behaved as expected |
| Red warning distance in simulation, cars at 20 cm/s | 74 cm dry and 88 cm wet, on average |
| Real boards | Sensors, LEDs and buzzer respond; joint tests to be recorded |

## 9. Limits of the prototype

- It is a table model. The sensor watches only 120 cm of road.
- Only driver A is warned at present.
- The wet-road setting is changed by hand.
- It has not been tested outdoors.

See `known-limitations.md` for the full list.

## 10. Next steps

1. Complete the hardware tests and record the results.
2. Add LEDs and a buzzer to node B.
3. Build the portable in-car unit with a third ESP32.
4. Use radar for real road distances, and LoRa for a longer wireless range.
5. Add a rain sensor to switch between dry and wet automatically.

## 11. Where to find more

| File | Contents |
|---|---|
| `README.md` | Installing, uploading and running |
| `README_node_A.md`, `README_node_B.md` | Details of each node |
| `pin-connection.md` | GPIO mapping |
| `architecture-diagram.png` | System architecture |
| `test_planning.md` | How the project is tested |
| `test-cases.md`, `integration_test.md` | Test steps |
| `test-results.md` | Results |
| `known-limitations.md` | Conditions where the system may fail |
| `references.md` | Papers, standards and articles |
