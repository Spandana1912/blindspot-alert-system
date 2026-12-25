# Test Cases

**Before each test:** both boards are powered, the first 120 cm of both roads is clear, and board A shows green. Watch the lights on board A. Cars move at about 20 cm/s unless stated.

## Component tests

|ID|Test|Steps|Expected result|
|-|-|-|-|
|TC-01|Ultrasonic sensor|Place a flat card at 30, 60 and 100 cm|`dist` is close to the real distance (target: within ±3 cm)|
|TC-02|IR sensor|Cover and uncover the IR sensor|`ir` changes from 0 to 1 and back|
|TC-03|LEDs and buzzer|Create caution, then danger|Both LEDs, then red + buzzer|

## System tests

|ID|Scenario|Steps|Expected result|
|-|-|-|-|
|TC-04|Empty roads|Leave both roads empty for 1 minute|Green all the time|
|TC-05|Car only on road B|Move car B to the bend|Caution on board A|
|TC-06|Car only on road A|Move car A to the bend|Board A stays green|
|TC-07|Both cars, dry road|Start both from 130 cm together|Red + buzzer when the cars are near 80 cm|
|TC-08|Both cars, wet road|Set `WET\\\_ROAD` to 1 on A, upload, repeat TC-07|Red comes earlier, near 94 cm|
|TC-09|Both cars at the bend|Cover both IR sensors|Red + buzzer|
|TC-10|Return to safe|Remove both cars after TC-09|Green after about 2 seconds|
|TC-11|Different speeds|Move car A at 25 cm/s and car B at 18 cm/s|Red before both reach the bend|

## Failure and special tests

|ID|Scenario|Steps|Expected result|
|-|-|-|-|
|TC-12|Board B fails|Unplug board B|Both LEDs blink, never green|
|TC-13|Board B recovers|Plug board B in again, road clear|Green returns by itself|
|TC-14|Parked car|Keep car B still at 80 cm, move car A to the bend|Caution, not red|
|TC-15|Wall in view|Place a box at 90 cm on road B and restart board B|Box is ignored; board A shows green|
|TC-16|Same ID on both boards|Upload `'A'` to both|Both LEDs blink|
|TC-17|Alert delay|Film board B's IR sensor and board A's LEDs in 240 fps slow motion and count frames (1 frame ≈ 4.2 ms)|Delay is recorded; caution should take a few tenths of a second at most|
|TC-18|Wireless range|Move board B away in steps of 5 m|Distance at which the LEDs start to blink is recorded|



