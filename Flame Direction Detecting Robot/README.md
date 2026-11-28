# Flame Direction Detecting Robot

An Arduino-based robot that drives forward until its two flame sensors detect a flame, detects which direction the flame is in, and turns toward it. A 4-digit 7-segment display shows the direction of the flame, and a buzzer sounds when a flame is detected.

## How it works

Two analog flame sensors (left and right) are read every 100 ms. Each reading is averaged over 4 samples and converted to a percentage (0% = no flame, 100% = strong flame). A sensor counts as "seeing" the flame when its value is at or above `SEE_PERCENT`.

| Left sensor | Right sensor | Action | Display | Buzzer |
|---|---|---|---|---|
| No flame | No flame | Move forward | 0 | Off |
| Flame | No flame | Turn left | 1 | On |
| No flame | Flame | Turn right | 2 | On |
| Flame | Flame | Left is stronger by more than `MARGIN`: turn left | 1 | On |
| Flame | Flame | Right is stronger by more than `MARGIN`: turn right | 2 | On |
| Flame | Flame | Both about equal (flame in front): move backward | 3 | On |

The display shows the direction code in the last digit (`0000`, `0001`, `0002`, `0003`). The display is refreshed continuously without blocking the sensor loop.

## Hardware

- Arduino (Uno or compatible)
- 2 x analog flame sensor modules
- L293D motor driver
- 2 x DC motors with wheels
- 4-digit 7-segment display (common anode)
- Buzzer
- Battery pack
- Jumper wires

## Pin connections

| Component | Arduino pin |
|---|---|
| Display segments A-G | 2, 3, 4, 5, 6, 7, 8 |
| Display digits 1-4 | 9, 10, 11, 12 |
| L293D IN1 (left motor) | 13 |
| L293D IN2 (left motor) | A2 |
| L293D IN3 (right motor) | A3 |
| L293D IN4 (right motor) | A4 |
| Left flame sensor (AO) | A0 |
| Right flame sensor (AO) | A1 |
| Buzzer | A5 |

Connect the flame sensors' VCC and GND to the Arduino 5V and GND. Power the L293D motor supply from the battery pack, and connect the battery GND, L293D GND and Arduino GND together (common ground).

## Setup

1. Mount the two flame sensors at the front of the robot, angled slightly left and right, so each one faces a different side.
2. Wire the components as in the table above.
3. Open [Flame_Direction_Detecting_Robot.ino](Flame_Direction_Detecting_Robot.ino) in the Arduino IDE.
4. Select your board and port, then upload.
5. Open the Serial Monitor at 9600 baud to see the sensor percentages and the chosen direction.

## Calibration

All settings are constants at the top of the sketch.

| Constant | Default | Meaning |
|---|---|---|
| `FLAME_LOW_IS_STRONG` | `true` | Set to `true` if the analog value gets lower when the flame is stronger (most modules) |
| `NO_FLAME_RAW` | 1023 | Raw reading with no flame. Measure it in your room |
| `STRONG_RAW` | 100 | Raw reading with a strong flame at close range |
| `SEE_PERCENT` | 10 | Minimum percentage for a sensor to count as detecting a flame |
| `MARGIN` | 8 | Percentage difference needed to prefer one side over the other |
| `LEFT_MOTOR_INVERT` | `false` | Set to `true` if the left motor turns the wrong way |
| `RIGHT_MOTOR_INVERT` | `true` | Set to `true` if the right motor turns the wrong way |

To calibrate, print the raw `analogRead` values with no flame and with a flame at close range. Put those numbers in `NO_FLAME_RAW` and `STRONG_RAW`.

## Safety

Test only with a small, controlled flame such as a candle, away from anything flammable, and with an adult or supervisor present. Never leave the robot running unattended near a flame.

## Files

- [Flame_Direction_Detecting_Robot.ino](Flame_Direction_Detecting_Robot.ino): Arduino sketch
- [README.md](README.md): this file

## Author

Subrat Kumar Singh
