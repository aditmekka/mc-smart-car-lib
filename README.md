# MC Smart Car

A kid-friendly Arduino library for a modular smart car. Every action is a plain English call you can read out loud — no pins, no protocols, no driver details in the sketch.

```cpp
#include <SmartCar.h>

void setup() {
  remote.begin();
  motors.begin();
  sonar.begin();
  line.begin();
}

void loop() {
  remote.poll();

  if (remote.up())        motors.forward(70);
  else if (remote.down()) motors.backward(70);
  else if (remote.left()) motors.turnLeft(60);
  else if (remote.right()) motors.turnRight(60);
  else if (remote.stop()) motors.stop();

  if (sonar.distanceCm() < 15) {
    motors.stop();
  }
}
```

## What it drives

| Module | Hardware | What kids call |
|---|---|---|
| `remote` | HC-05 Bluetooth, USB serial, or any serial port | `remote.poll()`, `remote.up()`, `remote.stop()` |
| `motors` | L298P dual H-bridge shield | `motors.forward(70)`, `motors.turnLeft(60)`, `motors.stop()` |
| `sonar` | HC-SR04 ultrasonic | `sonar.distanceCm()` — whole cm, or `-1` when nothing echoes |
| `line` | Three digital line sensors (left, centre, right) | `line.read()`, `line.center()`, `line.left()`, `line.right()` |
| `ServoMotor` | Any hobby servo | `ServoMotor arm(9); arm.to(90);` |

Speeds are 0–100 for direction calls and −100–100 for single wheels. Servo angles are 0–180 and clamped for you.

## Install

**Arduino IDE** — download this repo as a ZIP (Code → Download ZIP) and use *Sketch → Include Library → Add .ZIP Library*. The IDE will offer to install the `Servo` dependency.

**PlatformIO** — add it to `platformio.ini`:

```ini
lib_deps =
    https://github.com/aditmekka/mc-smart-car-lib.git
    arduino-libraries/Servo
```

## Set your pins

Before flashing, open [`src/Config/Config.h`](src/Config/Config.h) and fill in the pins for your wiring. Every value starts as `0` (not assigned yet). If your car has its own wiring, you can also build objects directly instead of using the defaults:

```cpp
Sonar mySonar(10, 11);
LineFollower myLine(12, 13, A0);
Motors myMotors(4, 5, 6, 7, 8, 9);
```

Notes:
- `MOTOR_*_INVERT` flips a motor if it spins the wrong way.
- `LINE_ACTIVE_LOW` is `true` for sensors that pull LOW over the line; set it to `false` for the opposite.
- Servos use Timer1, so PWM on pins D9 and D10 is unavailable while a servo is attached. Check this against your L298P shield's enable pins.

## Remote protocol

The library reads one character per event over serial at 9600 baud. Any app or serial terminal that sends these characters works:

| Character | Button |
|---|---|
| `U` `D` `L` `R` | up, down, left, right |
| `O` | ok |
| `B` | back |
| `*` `#` | star, hash |
| `0`–`9` | digits |
| `S` | stop |

Unknown characters are ignored. Directions stay active until another command or `S` arrives, so a phone app that sends a character when a button is pressed works without extra release logic. To add a different transport (IR, WiFi bridge), implement `RemoteSource`; kid sketches do not change.

## Examples

- [`examples/remote_drive`](examples/remote_drive/remote_drive.ino) — drive with the remote, stop before hitting something
- [`examples/line_follow`](examples/line_follow/line_follow.ino) — follow a line with three sensors
- [`examples/servo_arm`](examples/servo_arm/servo_arm.ino) — sweep a servo through its range

## Design docs

- [Project structure](docs/superpowers/specs/2026-12-14-project-structure-design.md)
- [Modules and API](docs/superpowers/specs/2026-12-14-library-modules-design.md)

## License

No license has been chosen yet.
