# Pin Connections (GPIO Mapping)

Both boards use the same pin numbers. They are defined in `config.h`.

## Board A (`UNIT_ID 'A'`): sensors, LEDs and buzzer

| Component | Component pin | ESP32 pin | Direction | Note |
|---|---|---|---|---|
| HC-SR04 | VCC | 5V / VIN | Power | |
| HC-SR04 | GND | GND | Ground | |
| HC-SR04 | TRIG | GPIO 5 | Output | |
| HC-SR04 | ECHO | GPIO 18 | Input | Through the voltage divider below |
| IR sensor | VCC | 3V3 | Power | Not 5V |
| IR sensor | GND | GND | Ground | |
| IR sensor | OUT | GPIO 19 | Input (pull-up) | LOW = object detected |
| Green LED | Long leg | GPIO 26 | Output | Through 220 Ω; short leg to GND |
| Red LED | Long leg | GPIO 27 | Output | Through 220 Ω; short leg to GND |
| BC547 | Base (B) | GPIO 25 | Output | Through 1 kΩ |
| BC547 | Emitter (E) | GND | Ground | |
| BC547 | Collector (C) | – | – | To buzzer − |
| Buzzer | + | 5V / VIN | Power | |

## Board B (`UNIT_ID 'B'`): sensors only

| Component | Component pin | ESP32 pin | Direction | Note |
|---|---|---|---|---|
| HC-SR04 | VCC | 5V / VIN | Power | |
| HC-SR04 | GND | GND | Ground | |
| HC-SR04 | TRIG | GPIO 5 | Output | |
| HC-SR04 | ECHO | GPIO 18 | Input | Through the voltage divider below |
| IR sensor | VCC | 3V3 | Power | Not 5V |
| IR sensor | GND | GND | Ground | |
| IR sensor | OUT | GPIO 19 | Input (pull-up) | LOW = object detected |
| Not connected | – | GPIO 25, 26, 27 | Output | Free for a buzzer and LEDs later |

## Voltage divider on ECHO (needed on both boards)

```
HC-SR04 ECHO ---[ 1 kΩ ]---+--- GPIO 18
                           |
                        [ 2 kΩ ]
                           |
                          GND
```

The HC-SR04 sends 5 V on ECHO, but an ESP32 pin is made for 3.3 V.

5 V × 2 / (1 + 2) = **3.33 V**

## Connection between the boards

There are no wires between A and B. They communicate by ESP-NOW wireless on Wi-Fi channel 1. Each board has its own USB power.
