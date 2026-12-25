# Known Limitations

Conditions where the system may fail or give a wrong warning.

## Sensing

|Condition|What may happen|Reason|Possible improvement|
|-|-|-|-|
|Real road distances|Cars are not detected early enough|The HC-SR04 reaches only a few metres, and the model uses 120 cm|Radar or long-range LiDAR|
|Soft, angled or very small objects|Distance is missing or wrong|They send back a weak echo|Flat card on the model cars; radar on real roads|
|Strong sunlight on the IR sensor|False or missed detection|Sunlight contains infrared light|Shade the sensor, or use a break-beam sensor|
|Heavy rain, fog, dust or strong wind|Less reliable readings|They disturb sound and infrared light; not tested|Radar and a weatherproof box|
|People, animals or other objects|Treated as a vehicle|The sensors only know that something is there|Camera with object detection|
|Two cars close together on one road|Only the nearest car is tracked|One distance value per sensor|More sensors, or radar that tracks several objects|

## Warning logic

|Condition|What may happen|Reason|Possible improvement|
|-|-|-|-|
|A car drives past the bend onto the other road|Brief false red|It triggers the other road's IR sensor while the first board still remembers it|Detect direction with two IR sensors per road|
|Object already on the road at start-up|It is ignored, even if it is a car|The board learns the road when it is switched on|Restart with a clear road|
|Object placed in view after start-up|Caution stays on|It looks like a stopped car|Restart the board|
|Very fast car|Less warning time than planned|The sensor sees only the last 120 cm|Longer sensor range|
|Sudden braking or acceleration|Arrival time is wrong for a moment|It assumes the present speed continues|Faster sensing and a better motion model|
|Wet or dry road|Must be set by hand|There is no rain or road sensor|Rain sensor on board A|

## Communication

|Condition|What may happen|Reason|Possible improvement|
|-|-|-|-|
|Boards far apart, or a hill between them|Link is lost; both LEDs blink|Weak 2.4 GHz signal|LoRa between the roadside units|
|Heavy Wi-Fi traffic nearby|Messages are lost or late|Shared 2.4 GHz band|Different channel, or LoRa|
|Someone sends false messages|False warning|Broadcast messages are not encrypted|Encrypted messages to a known board|



If messages stop for 500 ms, the system shows a blinking caution and does not show steady green.



## Hardware and scope

|Limitation|Effect|
|-|-|
|Only board A has LEDs and a buzzer|Only the driver on road A is warned at present|
|The portable in-car unit is not built yet|The warning is shown at the roadside, not inside the vehicle|
|Cellular communication and LoRa from the proposal are not included|Only short-range ESP-NOW is used|
|Breadboard wiring|Loose wires can cause wrong readings|
|USB or power bank supply|A board stops when its power fails; some power banks switch off at low load|
|Tested only as a small model|Results cannot be applied directly to real roads|



This is a student prototype. It must not be used as a real road safety device.

