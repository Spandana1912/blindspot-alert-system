# Component List

**Project:** Adaptive Portable Blindspot Alert Device (Invisible Danger Detector)

Prices are in Indian rupees (₹), checked online in December 2026, without delivery charges. Replace them with the price on your own bill where you have one.

## Electronics (boards A and B)

| No. | Component | Qty | Purpose | Unit cost (₹) | Total (₹) | Price source |
|---|---|---|---|---|---|---|
| 1 | ESP32 DevKit (WROOM-32, 30-pin) | 2 | Reads the sensors, decides the warning and sends messages wirelessly | 449 | 898 | probots.co.in |
| 2 | HC-SR04 ultrasonic sensor | 2 | Measures the distance to the car; speed and arrival time come from this | 76 | 152 | robocraze.com |
| 3 | IR obstacle sensor module | 2 | Confirms that a car has reached the bend | 23 | 46 | indianrobostore.com |
| 4 | Red LED, 5 mm | 1 | Danger light | 2 | 2 | Online listing |
| 5 | Green LED, 5 mm | 1 | Safe light (red + green together = caution) | 2 | 2 | Same as red LED |
| 6 | Active buzzer, 5 V | 1 | Sound warning in danger | 20 | 20 | Estimate |
| 7 | BC547 NPN transistor | 1 | Switches the buzzer so that the ESP32 pin is not overloaded | 4 | 4 | Online listing |
| 8 | Resistor 220 Ω | 2 | Limits the LED current | 2 | 4 | Estimate |
| 9 | Resistor 1 kΩ | 3 | ECHO voltage divider (2) and transistor base (1) | 2 | 6 | Estimate |
| 10 | Resistor 2 kΩ | 2 | ECHO voltage divider | 2 | 4 | Estimate |
| 11 | Breadboard, 830 points | 2 | Holds the circuit without soldering | 100 | 200 | probots.co.in |
| 12 | Jumper wires, pack of 40 | 2 | Connections | 35 | 70 | thingbits.in |
| 13 | USB data cable | 2 | Uploading code and power | 100 | 200 | Estimate |
| | **Electronics total** | | | | **1,608** | |

## Physical model

| No. | Item | Qty | Purpose | Unit cost (₹) | Total (₹) | Price source |
|---|---|---|---|---|---|---|
| 14 | Foam board or cardboard base, 170 × 90 cm | 1 | Road and bend | 150 | 150 | Estimate |
| 15 | Cardboard hill or wall, 20 cm high | 1 | Blocks the view between the two roads | 50 | 50 | Estimate |
| 16 | Toy cars with an 8 × 8 cm front card | 2 | Vehicles | 100 | 200 | Estimate |
| | **Model total** | | | | **400** | |

## Summary

| | Cost (₹) |
|---|---|
| Electronics | 1,608 |
| Physical model | 400 |
| **Prototype total** | **2,008** |

Not included: two power banks or USB chargers, because these are usually already available.

## Planned addition: portable in-car unit

| Component | Qty | Purpose | Approx. cost (₹) |
|---|---|---|---|
| ESP32 DevKit | 1 | Receives the warning inside the vehicle | 449 |
| Red LED, green LED, 2 × 220 Ω | 1 set | Visual warning | 8 |
| Buzzer, BC547, 1 kΩ | 1 set | Sound warning | 26 |
| Power bank, or Li-ion cell + TP4056 + 5 V boost converter | 1 | Portable power | Depends on the choice |
