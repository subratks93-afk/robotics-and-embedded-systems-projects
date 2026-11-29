# Automatic Parking Robot

An ESP32-based robot that drives forward, slows down when it sees the parking line, and parks itself when it gets close to the wall or obstacle ahead. A 16x2 LCD shows the distance, line status and robot state.

## How it works

The robot has three states:

| State | When | What the robot does | LCD line 2 |
|---|---|---|---|
| `DRIVE` | Parking line not seen yet | Drives forward at full speed | Driving |
| `CREEP` | Black parking line seen | Moves slowly in short pulses (14 ms on, 26 ms off) | Parking slow |
| `PARKED` | Line seen and the obstacle is 20 cm or closer for 2 readings in a row | Stops | PARKED! |

- Two IR sensors look at the ground. If either one sees the black line, the robot enters `CREEP` and stays in slow mode.
- An ultrasonic sensor measures the distance ahead every 60 ms. Objects before the parking line are ignored. The robot parks only after it has seen the line.
- Two close readings in a row are needed to park, so a single wrong reading does not stop the robot.
- In `CREEP` the motors are switched off while the distance is measured, which reduces motor noise on the ultrasonic readings.
- After parking, the robot stays stopped until it is reset.
- The Serial Monitor (115200 baud) prints the distance, line status and IR sensor values.

## Hardware

- ESP32 development board
- 2 x IR line sensor modules
- HC-SR04 ultrasonic sensor
- Motor driver (4 input pins)
- 2 x DC motors with wheels
- 16x2 LCD (parallel, 4-bit mode, no I2C)
- Battery pack
- Jumper wires

## Pin connections

| Component | ESP32 pin |
|---|---|
| IR sensor 1 (OUT) | GPIO 34 |
| IR sensor 2 (OUT) | GPIO 35 |
| Ultrasonic TRIG | GPIO 18 |
| Ultrasonic ECHO | GPIO 19 |
| Ultrasonic VCC | 3.3 V |
| Ultrasonic GND | GND |
| Motor driver IN1 | GPIO 25 |
| Motor driver IN2 | GPIO 26 |
| Motor driver IN3 | GPIO 27 |
| Motor driver IN4 | GPIO 32 |
| LCD RS | GPIO 13 |
| LCD E | GPIO 14 |
| LCD D4 | GPIO 33 |
| LCD D5 | GPIO 2 |
| LCD D6 | GPIO 21 |
| LCD D7 | GPIO 22 |

Notes on the wiring:

- The HC-SR04 is powered from the ESP32 3.3 V pin, so its ECHO pin outputs 3.3 V and can be connected directly to GPIO 19. No voltage divider is needed. If you power the HC-SR04 from 5 V instead, ECHO outputs 5 V, which is too high for the ESP32, so add a voltage divider (for example 1 kΩ and 2 kΩ) between ECHO and GPIO 19.
- GPIO 34 and 35 are input-only pins, which is fine for the IR sensors.
- GPIO 2 is a boot pin on the ESP32. If upload or boot fails, disconnect the LCD D5 wire while uploading, or move D5 to another free pin and change the `LiquidCrystal` line in the code.
- Power the motor driver from the battery pack, and connect the battery GND, motor driver GND and ESP32 GND together (common ground).

## Setup

1. Mount the IR sensors at the front, facing the ground. Mount the ultrasonic sensor at the front, facing forward.
2. Wire the components as in the table above.
3. Open [PARKING_ROBOT.ino](PARKING_ROBOT.ino) in the Arduino IDE.
4. Select your ESP32 board and port, then upload.
5. Place the robot a short distance before the black parking line, with a wall or obstacle behind the line. Switch it on.

## Settings

All settings are constants at the top of the sketch.

| Constant | Default | Meaning |
|---|---|---|
| `IR_LINE_LEVEL`, `IR2_LINE_LEVEL` | `HIGH` | Sensor output level when the sensor is over the black line. Change to `LOW` if your sensors work the other way round |
| `PARK_CM` | 20 | Distance (cm) at which the robot parks |
| `MEASURE_MS` | 60 | Time between distance and sensor readings |
| `CREEP_PERIOD_MS` | 40 | Length of one slow-mode cycle |
| `CREEP_ON_MS` | 14 | How long the motors run in each slow-mode cycle |

If the robot stops too late, increase `PARK_CM`. It keeps moving a little after the stop reading because of its momentum. To check the sensors, open the Serial Monitor and watch the `Distance` and `Line` values.

## Notes

- Ultrasonic readings may be wrong when the obstacle is at an angle or made of soft material. A reading of 999 means no echo was received.
- Use fresh batteries. Low voltage makes the motors slow and can reset the ESP32.

## Files

- [PARKING_ROBOT.ino](PARKING_ROBOT.ino): Arduino sketch
- [README.md](README.md): this file

## Author

Subrat Kumar Singh
