# Pit Detection and Avoidance Robot

An Arduino-based robot that drives forward on a surface and avoids falling off edges or pits. Three downward-facing IR sensors (left, center, right) detect the missing floor, and the robot stops, reverses and turns away.

## How it works

Three IR sensors point at the floor. When a sensor no longer sees the surface (an edge or pit), its output goes `HIGH`. The robot then reacts:

| Left | Center | Right | Action |
|---|---|---|---|
| Floor | Floor | Floor | Move forward |
| Pit | Floor | Floor | Turn right (away from the pit) |
| Floor | Floor | Pit | Turn left (away from the pit) |
| Pit | Floor | Pit | Stop, reverse, spin right |
| Any | Pit | Any | Stop, reverse, then spin away from the pit |

When the center sensor sees a pit, the robot spins left if only the right sensor also sees a pit, and spins right in all other cases.

## Hardware

- Arduino (Uno or compatible)
- 3 x IR obstacle/proximity sensor modules
- L293D motor driver
- 2 x center-shaft DC motors with wheels
- Battery pack
- Jumper wires

## Pin connections

| Component | Arduino pin |
|---|---|
| Left IR sensor (OUT) | 2 |
| Center IR sensor (OUT) | 8 |
| Right IR sensor (OUT) | 3 |
| L293D input for left motor (M1) | 4 |
| L293D input for left motor (M2) | 5 |
| L293D input for right motor (M3) | 6 |
| L293D input for right motor (M4) | 7 |

Connect the IR sensors' VCC and GND to the Arduino 5V and GND. Power the L293D motor supply from the battery pack, and connect the battery GND, L293D GND and Arduino GND together (common ground).

## Setup

1. Mount the three IR sensors at the front of the robot, facing down toward the floor.
2. Wire the components as in the table above.
3. Open [pit_detector_ir3.ino](pit_detector_ir3.ino) in the Arduino IDE.
4. Select your board and port, then upload.
5. Place the robot on a table and switch it on.

## Sensor polarity

Most IR modules output `LOW` over a surface (the indicator LED lights) and `HIGH` over empty space (the LED turns off). This code treats `HIGH` as a pit:

```cpp
bool pitLeft   = (digitalRead(irLeft)   == HIGH);
bool pitCenter = (digitalRead(irCenter) == HIGH);
bool pitRight  = (digitalRead(irRight)  == HIGH);
```

If your robot turns on the table and drives off the edge, your sensors work the other way round. Change `== HIGH` to `== LOW` in these three lines.

To test the sensors, upload a short sketch that prints `digitalRead(2)`, `digitalRead(8)` and `digitalRead(3)` to the Serial Monitor. Compare the values over the table and over empty space.

**Sensor range:** turn the small potentiometer on each IR module until the sensor reliably sees the table surface but loses it at the edge.

## Tuning

| What to change | Where | Effect |
|---|---|---|
| Reverse time | `moveBackward(); delay(400);` | Lower it on a small table. There is no rear sensor, so a long reverse can take the robot off the back edge |
| Turn time | `spinLeft/spinRight(); delay(400);` | Higher values turn the robot further away from the edge |
| Loop speed | `delay(100);` at the end of `loop()` | Lower values react faster |

## Notes

- On a small table the robot reaches an edge quickly and turns often. This is expected. Test on a larger surface to see its normal behaviour.
- Mount the sensors near the front edge so the robot stops before its wheels leave the surface.
- Use fresh batteries. Low voltage makes the motors slow and the robot stop late.

## Files

- [pit_detector_ir3.ino](pit_detector_ir3.ino): Arduino sketch
- [README.md](README.md): this file

## Author

Subrat Kumar Singh
