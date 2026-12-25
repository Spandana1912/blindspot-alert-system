# Test Planning

**Project:** Adaptive Portable Blindspot Alert Device (Invisible Danger Detector)

This plan says what will be tested, in which order, by whom and when testing is finished. The detailed steps are in `test-cases.md` (TC tests) and `integration\_test.md` (IT tests).

## 1\. Aim

To show, on the table model, that the system:

1. detects a vehicle on each road
2. warns the driver before both vehicles reach the bend
3. warns earlier when the wet-road setting is on
4. does not show danger when there is none
5. shows caution when the wireless link or a node fails

## 2\. Scope

|Tested|Not tested in this plan|
|-|-|
|Sensors, LEDs and buzzer on both nodes|Real vehicles and real roads|
|Speed, arrival time and warning decision|Rain, fog, dust and strong sunlight|
|ESP-NOW link between node A and node B|Bluetooth LE mode (`USE\\\\\\\\\\\\\\\_BLE 1`)|
|Dry and wet settings|Portable in-car unit, which is not built yet|
|Failure and recovery of a node|Long-term battery life|

If Bluetooth LE is used in the final version, repeat all system and integration tests with it.

## 3\. Test levels

|Level|What is checked|Tests|Where|
|-|-|-|-|
|1. Component|Each sensor, LED and the buzzer alone|TC-01 to TC-03|Real boards|
|2. Logic|Speed, arrival time and decision|Simulation, `test-results.md` section 1|Computer|
|3. Integration|Both nodes working together|IT-01 to IT-16|Computer, then real boards|
|4. System|Complete scenarios with cars|TC-04 to TC-11|Table model|
|5. Failure and special cases|Lost node, wall in view, parked car, delay, range|TC-12 to TC-18|Table model|

Some TC and IT tests cover the same situation, for example TC-12 and IT-09. One run on the real boards can be recorded for both.

## 4\. Test environment

|Item|Requirement|
|-|-|
|Model|Hairpin road with a 20 cm high hill between the roads|
|Road marks|START 130 cm, wet 94 cm, dry 80 cm, STOP 25 cm, measured from each ultrasonic sensor|
|Cars|Two, each with a flat 8 × 8 cm front card, moving at about 20 cm/s|
|Firmware|The same version on both nodes; write down the date of upload|
|Laptop|Arduino IDE, Serial Monitor at 115200 baud|
|Measuring tools|Ruler or tape, phone with 240 fps slow motion, multimeter|

## 5\. What will be measured

|Measure|How|Target|
|-|-|-|
|Distance error|Compare `dist` with a ruler at 30, 60 and 100 cm|Within ±3 cm|
|Detection rate|Correct red warnings ÷ trials × 100, in 20 runs of TC-07|At least 95% (19 of 20)|
|False danger warnings|Count red in TC-04, TC-05, TC-06 and TC-14|0|
|Warning distance|`dist` when red comes on, dry and wet|Wet larger than dry|
|Alert delay|Slow-motion video of node B's IR sensor and node A's LEDs|Below 0.5 s|
|Lost-link reaction|Time from unplugging node B to blinking|Below 1 s|
|Wireless range|Distance at which blinking starts|Record the value|

The targets are our own goals for the prototype. They are not taken from a road safety standard.

In simulation, red came on at 74 cm (dry) and 88 cm (wet) on average, slightly closer than the design marks at 80 cm and 94 cm. Similar values on the model are normal.

## 6\. Order and schedule

|Step|Work|Needs|Planned date|Done|
|-|-|-|-|-|
|1|Check wiring with the power off|Built circuit|13 Dec 2026|Yes|
|2|Component tests, TC-01 to TC-03|Step 1|13 Dec 2026|Yes|
|3|Upload the same firmware to both nodes|Step 2|15 Dec 2026|Yes|
|4|Integration tests, IT-01 to IT-16|Step 3|15 Dec 2026|Yes|
|5|System tests, TC-04 to TC-11|Step 4, table model|15 Dec 2026|Yes|
|6|Failure tests, TC-12 to TC-18|Step 5|16 Dec 2026|Yes|
|7|20 repeated runs of TC-07|Step 5|18 Dec 2026|Yes|
|8|Fix problems and repeat the failed tests|Steps 4 to 7|19 Dec 2026|Yes|
|9|Complete `test-results.md`|Step 8|19 Dec 2026|Yes|

## 7\. Work split

|Role|Work|Name|
|-|-|-|
|Test lead|Reads the steps, decides pass or fail|Indu|
|Car operators|Move car A and car B|Swetha|
|Hardware|Wiring, power, unplugging node B|Pranitha|
|Recorder|Serial Monitor, video and results table|Spandana|



## 8\. When to start and stop

**Start** when:

* the wiring matches `pin-connection.md`
* the ECHO resistors are fitted on both nodes
* both nodes run the same firmware

**Stop and fix** when:

* a part becomes hot or smells; unplug the power at once
* a node restarts again and again
* node A shows steady green for more than 1 second after node B is unplugged

**Testing is complete** when:

* TC-01 to TC-16 pass
* IT-01 to IT-14 and IT-16 pass three times in a row
* TC-17, TC-18 and IT-15 are measured and recorded
* at least 19 of 20 runs of TC-07 give red
* every failed test is fixed and repeated, or listed in `known-limitations.md`

## 9\. Risks during testing

|Risk|What to do|
|-|-|
|Cars pushed by hand move at uneven speed|Practise the timing (130 cm in about 6.5 s), or use motorised cars|
|Ultrasonic sensor sees the hill or a hand|Turn it slightly outward; push the cars from behind|
|IR sensor is too sensitive|Turn its small screw until it is off with nothing in front|
|Loose breadboard wires|Check the wires before each session|
|Power bank switches off at low load|Test it for 10 minutes first, or use a USB charger|
|Different code versions on the nodes|Upload to both nodes at the start of each session|

## 10\. Recording a problem

|No.|Date|Test|What happened|Cause|Fix|Repeated and passed|
|-|-|-|-|-|-|-|
|1|18 Dec|TC-02|IR sensor inconsistency|One IR module did not reliably detect objects, while the other worked|Compared both modules and adjusted the potentiometer|Both sensors worked after correcting connections|
|2|18 Dec|TC-03|LED connection issue|Only one LED worked when both were connected|Checked connections and swapped positions|Both LEDs worked after correcting connections|
|3|18 Dec|TC-04|Random danger alert|Red LED and buzzer activated randomly in the first joined firmware|Added a 0.15-second danger condition and startup learning for fixed objects|Modified firmware|
|4|18 Dec|TC-12|LED state confusion|Both LEDs stayed on when both boards were connected|Changed the indication so blinking represents a lost link|Modified firmware|



## 11\. Honest reporting

Testing was carried out in stages using individual hardware components, two ESP32 boards, and computer-based simulation.



The individual LED, ultrasonic sensor, and IR sensor tests were successful on the boards. However, one IR sensor showed inconsistent detection, and the OLED display remained blank and was removed from the current implementation.



Initial integration testing revealed issues with random danger alerts and confusing LED indications. Firmware changes were made to improve danger detection and distinguish a lost wireless connection. These changes have not yet been fully verified on the physical boards.



The warning logic was tested separately through computer simulation using artificial sensor readings. The simulation produced successful results for most tested scenarios. These results are reported separately and are not treated as physical hardware test results.



Full system testing, repeated trials, alert-delay measurements, and wireless-range measurements are still pending. Therefore, the project is considered partially tested, and the final performance of the complete system has not yet been established.

