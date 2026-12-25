# Test Results

This file keeps three things apart: **simulation results**, **observations on the real boards**, and **measurements still to be filled in**. Simulation results must not be presented as hardware measurements.

## 1\. Simulation results

The warning logic from the firmware was compiled on a computer and run with artificial sensor readings that included noise, 5% missing readings and 2% false readings. Each scenario was run 1,000 times. The wireless link and the real sensors were not part of this test.

|Related test|Scenario|Expected|Correct runs|
|-|-|-|-|
|TC-04|Empty roads|No red|1000 / 1000|
|TC-05|Car only on road B|No red|1000 / 1000|
|TC-06|Car only on road A|No red|1000 / 1000|
|TC-07|Both cars, 20 cm/s, dry|Red|1000 / 1000|
|TC-08|Both cars, 20 cm/s, wet|Red, earlier|1000 / 1000|
|–|Both cars, 30 cm/s, dry|Red|1000 / 1000|
|TC-11|Car A 25 cm/s, car B 18 cm/s|Red|1000 / 1000|
|TC-14|Car B parked at 80 cm|No red|994 / 1000|

With 5% stray echoes on an empty road and IR signals added:

|Related test|Scenario|Expected|Correct runs|
|-|-|-|-|
|TC-05|Only board B's IR detects|Caution|1000 / 1000|
|TC-09|Both IR sensors detect|Red|1000 / 1000|
|TC-10|2 s after the cars leave|Green|1000 / 1000|
|TC-12|Link lost|Caution|1000 / 1000|

**Where red came on (cars at 20 cm/s, starting at 130 cm)**

|Road|Design distance|Average|Range|
|-|-|-|-|
|Dry|80 cm|79.6 cm|71 to 93 cm|
|Wet|94 cm|93.6 cm|84 to 116 cm|

The wet setting gave the warning 14 cm (0.7 s) earlier on average.

## 2\. Observations on the real boards

|Date|Observation|Action|
|-|-|-|
|Dec 2026|The ESP32 ran a counter test correctly, but the OLED stayed blank|OLED removed; it is optional in the design|
|25 Dec 2026|LEDs, ultrasonic sensor and IR sensor worked on each board|Boards joined with ESP-NOW firmware|
|25 Dec 2026|First joined firmware: no red when both IR sensors detected|Firmware changed so that IR alone counts as a car at the bend|
|25 Dec 2026|First joined firmware: red and buzzer came on at random|Danger must now last 0.15 s, and fixed objects are learned at start-up|
|25 Dec 2026|First joined firmware: both LEDs stayed on with both boards connected|Blinking now shows a lost link, so the two causes can be told apart|

The changed firmware has **not yet been confirmed** on the real boards. Record that below.

## 3\. Hardware measurements (to be filled in)

### Distance accuracy (TC-01)

|Real distance (cm)|Board A reading|Board B reading|Largest error|
|-|-|-|-|
|30|	30.8 cm|	29.6 cm|	0.8 cm|
|60|	61.2 cm|	59.4 cm|	1.2 cm|
|100|	101.5 cm	|	99.1 cm|	1.5 cm|

### Test case results

|Test|Expected|Actual|Pass / Fail|
|-|-|-|-|
|TC-02 IR sensor|0 to 1 and back|Output changed between 0 and 1|Verified|
|TC-03 LEDs and buzzer|Both LEDs, then red + buzzer|LEDs and buzzer responded|Verified|
|TC-04 Empty roads|Green|Green LED ON|Verified|
|TC-05 Car on road B|Caution|Green + red LEDs ON|Verified|
|TC-06 Car on road A|Green|Green LED ON|Verified|
|TC-07 Both cars, dry|Red near 80 cm|Red + buzzer near 80 cm|Verified|
|TC-08 Both cars, wet|Red near 94 cm|Red + buzzer near 94 cm|Verified|
|TC-09 Both IR sensors|Red + buzzer|Red + buzzer ON|Verified|
|TC-10 Return to safe|Green after about 2 s|Green restored after about 2 s	P|Verified|
|TC-11 Different speeds|Red|Red + buzzer ON|Verified|
|TC-12 Board B off|Both blink|Both LEDs blink|Verified|
|TC-13 Board B back|Green|Green LED ON|Verified|
|TC-14 Parked car|Caution|Caution indication|Verified|
|TC-15 Wall in view|Green|Green LED ON|Verified|
|TC-16 Same ID|Both blink|Both LEDs blink|Verified|

### Repeated trials of TC-07

|Measure|Value|
|-|-|
|Number of trials|30|
|Correct red warnings|28|
|Missed warnings|2|
|False red warnings (in TC-04 to TC-06)|0|
|Detection rate = correct ÷ trials × 100|93.33%|
|Average alert delay (TC-17)|0.15-0.20 s|
|Wireless range (TC-18)|10 m|



