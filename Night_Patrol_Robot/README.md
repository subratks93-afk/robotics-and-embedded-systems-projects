# Night Patrol Robot

A small security robot built with an Arduino Nano. It patrols only in the dark with its LED headlight on. If the PIR sensor detects a person, the robot stops and the buzzer beeps until the movement is gone. In the light, the robot stays stopped.

Sketch: [Night_Patrol_Robot.ino](Night_Patrol_Robot.ino)

## Components

| Part | Notes |
|---|---|
| Arduino Nano | Main controller |
| LDR sensor module | Must have a digital output (DO) pin |
| PIR sensor (HC-SR501) | Detects a moving person |
| L293D motor driver IC | Drives the two motors |
| 2 DC gear motors with wheels | Left and right drive |
| Castor wheel and chassis | Balance and mounting |
| White LED + 220 ohm resistor | Headlight |
| Active buzzer (5 V) | Alarm |
| Battery (7-9 V) and switch | Powers the motors and the Nano (Vin) |
| Jumper wires | Connections |

## Wiring

| From | To |
|---|---|
| LDR module VCC / GND / DO | Nano 5V / GND / **D11** |
| PIR VCC / GND / OUT | Nano 5V / GND / **D2** |
| Buzzer (+) / (-) | **D3** / GND |
| LED anode (through 220 ohm) / cathode | **D4** / GND |
| L293D pin 2 (1A) | D7 |
| L293D pin 7 (2A) | D8 |
| L293D pin 10 (3A) | D9 |
| L293D pin 15 (4A) | D10 |
| L293D pin 1 and pin 9 (enable) | 5V (always enabled) |
| L293D pin 16 (VCC1) | 5V |
| L293D pin 8 (VCC2) | Battery + |
| L293D pins 4, 5, 12, 13 | GND |
| Left motor | L293D pins 3 and 6 |
| Right motor | L293D pins 11 and 14 |
| Battery + (through switch) | Nano Vin |
| Battery - | Nano GND |

All grounds (Nano, L293D, battery, sensors) must be connected together.

L293D pin 1 is next to the notch, counting anticlockwise.

## How it works

Every 50 ms the Arduino does the following:

1. **Light check.** It reads the LDR module. If it is not dark, the motors stop, the buzzer goes off, the LED goes off, and nothing else happens.
2. **Dark.** The LED headlight turns on and the patrol starts.
3. **Movement check.** It reads the PIR. If the PIR is HIGH, the robot enters the ALARM state at once, in any patrol state.
4. **Patrol cycle.** If there is no movement, the robot repeats these states:

| State | What the robot does | Time |
|---|---|---|
| FORWARD | Drives forward | 1.5 s |
| SETTLE | Stands still so the PIR can calm down | 3.5 s |
| SCAN | Stands still and watches the PIR | 2.5 s |
| TURN | Turns right, then left next time, and so on | 0.4 s |

5. **Alarm.** In ALARM the motors stay stopped and the buzzer beeps (200 ms on, 200 ms off). Each new movement restarts a 4-second timer. When the PIR has been quiet for 4 seconds, the buzzer stops and the robot turns and continues the patrol.

The PIR keeps its output HIGH for a few seconds after the last movement (set by its time-delay pot), so the alarm can last a little longer than 4 seconds.

## Settings

These are at the top of the sketch.

| Setting | Default | Meaning |
|---|---|---|
| `PATROL_LEVEL` | `HIGH` | LDR module reading that means "dark". Most modules give HIGH in the dark. If the robot moves in the light instead, change it to `LOW`. |
| `FORWARD_MS` | 1500 | Drive time per leg |
| `SETTLE_MS` | 3500 | Wait time for the PIR to calm down after moving |
| `SCAN_MS` | 2500 | Listening time while standing still |
| `TURN_MS` | 400 | Turn time |
| `ALARM_MIN_MS` | 4000 | Alarm lasts until this long after the last movement |

## Upload

1. Open `Night_Patrol_Robot.ino` in the Arduino IDE.
2. Select **Tools > Board > Arduino Nano**.
3. Select the correct **Port**. If the upload fails, try **Tools > Processor > ATmega328P (Old Bootloader)**.
4. Click Upload.
5. Open the Serial Monitor at 9600 baud to see messages.

## Testing

1. Lift the robot so the wheels are off the ground, or disconnect the motors.
2. Power it on and wait about 30 seconds for the PIR to settle. The sketch has no warm-up delay, so the PIR may false-trigger at first.
3. Cover the LDR with your hand. The LED turns on and "Dark - patrol started." appears. Uncover it and the robot stops.
4. In the dark, wave your hand in front of the PIR. The robot stops, the buzzer beeps, and "PERSON DETECTED!" appears.
5. If a wheel spins the wrong way, swap that motor's two wires on the L293D.
6. Adjust `FORWARD_MS` and `TURN_MS` for your chassis.

## Troubleshooting

| Problem | What to check |
|---|---|
| Robot moves in the light and stops in the dark | Change `PATROL_LEVEL` to `LOW` |
| LDR never switches | Turn the small pot on the LDR module, and check DO is on D11 |
| Buzzer beeps with nobody there | Turn the PIR sensitivity pot down, keep the PIR firmly mounted, keep it away from fans and heaters, and wait for it to settle after power-up |
| Alarm lasts too long | Turn the PIR time-delay pot fully anticlockwise |
| Motors do nothing | Check the battery, the L293D pin 8 supply, the enable pins (1 and 9) on 5V, and the common ground |
| Nano resets when the motors start | Use a charged battery, and add a 100 uF capacitor across the motor supply |
| Upload fails | Check the board, port and processor settings (see Upload) |
