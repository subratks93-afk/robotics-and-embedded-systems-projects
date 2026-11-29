# Motion Following Robot

An Arduino Uno robot that uses a PIR motion sensor to detect a human. While motion is sensed, the robot moves forward and an LED turns on. A 16x2 LCD shows the detection status and how long the human has been sensed.

## How it works

The PIR sensor output goes `HIGH` when it senses human motion.

| PIR output | Robot | LED | LCD line 1 | LCD line 2 |
|---|---|---|---|---|
| `HIGH` (motion) | Moves forward | On | Human Detected | Live sensing time (`Time: 4.2 s`) |
| `LOW` (no motion) | Stopped | Off | No Human | Last sensing time is kept |

- When motion starts, a timer begins. The time on the LCD updates every 100 ms.
- When the motion stops, the robot stops and the LCD keeps the last sensed time.
- The sensing time is also printed on the Serial Monitor (9600 baud).

The robot moves straight ahead while it senses motion. It does not steer toward the person.

## Hardware

- Arduino Uno
- PIR motion sensor
- L293D motor driver
- 2 x DC motors with wheels
- LED (with a series resistor)
- 16x2 LCD (parallel, 4-bit mode, no I2C)
- Battery pack
- Jumper wires

## Pin connections

| Component | Arduino pin |
|---|---|
| PIR sensor (OUT) | 2 |
| LED | 3 |
| L293D input for left motor (M1) | 4 |
| L293D input for left motor (M2) | 5 |
| L293D input for right motor (M3) | 6 |
| L293D input for right motor (M4) | 10 |
| LCD RS | 7 |
| LCD E | 8 |
| LCD D4 | 9 |
| LCD D5 | 11 |
| LCD D6 | 12 |
| LCD D7 | 13 |

Connect the PIR sensor's VCC and GND to the Arduino 5V and GND. Power the L293D motor supply from the battery pack, and connect the battery GND, L293D GND and Arduino GND together (common ground).

## Setup

1. Wire the components as in the table above.
2. Open [MOTION_FOLLOWING_ROBOT.ino](MOTION_FOLLOWING_ROBOT.ino) in the Arduino IDE.
3. Select **Arduino Uno** and the correct port, then upload.
4. Switch the robot on and wait about 30-60 seconds. The PIR sensor needs this time to warm up and may trigger randomly before that.
5. Move in front of the sensor. The robot should move forward, the LED should light up, and the LCD should show "Human Detected" with the sensing time.

## Tuning

| What to change | Effect |
|---|---|
| Sensitivity and delay potentiometers on the PIR module | Adjust the detection range and how long the output stays `HIGH` after motion |
| `delay(1500)` in `setup()` | Length of the startup message |
| `millis() - lastLcd >= 100` | How often the LCD time refreshes |

If the robot moves the wrong way, swap the two wires of that motor on the L293D output, or swap the `HIGH` and `LOW` values in `moveForward()`.

## Notes

- The PIR sensor keeps its output `HIGH` for a few seconds after the last movement. This is set by the delay potentiometer on the module.
- Place the PIR sensor away from the motors and the battery pack to avoid false triggers.
- Use fresh batteries. Low voltage makes the motors slow.

## Files

- [MOTION_FOLLOWING_ROBOT.ino](MOTION_FOLLOWING_ROBOT.ino): Arduino sketch
- [README.md](README.md): this file

## Author

Subrat Kumar Singh
