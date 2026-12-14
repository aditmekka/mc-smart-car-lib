# Smart Car Library — Modules and Implementation Design

Date: 2026-12-14
Status: Draft for approval
Companion to: `2026-12-14-project-structure-design.md`

## Intent

Define what `SmartCar.h` exposes to kids and how each module is built behind it. The kid writes plain calls they can read aloud; the teacher sets pins and transports in `Config.h`. This document is the API contract the modules are implemented against.

## Platform constraints

- Arduino Uno (ATmega328P, 16 MHz, 2 KB SRAM, 32 KB flash), Arduino framework, C++11 (no C++14/17 features).
- No heap use, no `String`, no STL containers, no exceptions. Fixed-size buffers only.
- Public API uses plain types: `int`, `bool`, `uint8_t`, no pointers, no templates.
- Timer conflict: the Arduino `Servo` library uses Timer1, which stops PWM on D9 and D10. Check the L298P shield pinout against this before fixing `Config.h` pins.
- Pin numbers, polarities, and inversion flags live only in `Config.h` as `constexpr` constants, never as `#define`.

## Kid-facing example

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

  if (remote.up())         motors.forward(70);
  else if (remote.down())  motors.backward(70);
  else if (remote.left())  motors.turnLeft(60);
  else if (remote.right()) motors.turnRight(60);
  else if (remote.stop())  motors.stop();

  if (sonar.distanceCm() < 15) {
    motors.stop();
  }
}
```

```cpp
line.read();
if (line.center())      motors.forward(50);
else if (line.left())   motors.turnLeft(40);
else if (line.right())  motors.turnRight(40);
else                    motors.stop();
```

```cpp
ServoMotor arm(9);      // pin given by the teacher, not a global
void setup() { arm.begin(); arm.to(90); }
```

`#include <SmartCar.h>` defines global default instances `remote`, `motors`, `sonar`, `line` built from `Config.h` defaults. Servos are declared by the sketch because each car names and wires them differently.

## File layout

```
src/
  SmartCar.h              umbrella include; declares globals
  SmartCar.cpp            defines the global instances
  Config/Config.h         pins, active levels, inversions, protocol chars
  Remote/
    RemoteButton.h        enum class Button
    RemoteSource.h        abstract input backend
    SerialRemoteSource.h/.cpp   Stream-based backend (HC-05, USB, WiFi bridge)
    Remote.h/.cpp         kid-facing facade
  Motors/
    Motors.h/.cpp         L298P dual-channel driver
  Sonar/
    Sonar.h/.cpp          HC-SR04
  LineFollower/
    LineFollower.h/.cpp   three digital inputs
  Servo/
    ServoMotor.h/.cpp     thin wrapper over Arduino Servo
```

## Module boundaries

- A module may include its own headers, `Config.h`, and Arduino core headers. No module includes another module's headers.
- `SmartCar.h` includes every public module header and declares the four global objects. `SmartCar.cpp` defines them with `Config.h` pins.
- Every driver class also has a constructor taking explicit pins so the teacher can build a second instance with different wiring; the globals simply use the defaults.

## Modules

### Remote

Purpose: one input vocabulary regardless of transport. A phone app over HC-05, a USB serial console, an IR remote, or a WiFi module bridged over UART all reach the kid as the same buttons.

`RemoteButton.h`:

```cpp
enum class Button : uint8_t {
  None, Up, Down, Left, Right, Ok, Back, Star, Hash,
  Digit0, Digit1, Digit2, Digit3, Digit4,
  Digit5, Digit6, Digit7, Digit8, Digit9
};
```

`RemoteSource.h` — backend interface:

```cpp
class RemoteSource {
public:
  virtual void begin() = 0;
  // Returns true and sets `out` when an event is waiting.
  // `out` may be Button::None, which is the explicit stop event.
  virtual bool read(Button& out) = 0;
};
```

`SerialRemoteSource(Stream& port, unsigned long baud = 9600)` implements `RemoteSource` over any Arduino `Stream`. Default single-character protocol: `U D L R` directions, `O` Ok, `B` Back, `*` Star, `#` Hash, `0`–`9` digits, `S` stop (maps to `Button::None`). Unknown characters are ignored. The mapping is a table in `Config.h` so a different controller app only needs new characters, not a new class.

`Remote` — facade:

```cpp
class Remote {
public:
  Remote(RemoteSource& source);
  void begin();
  bool poll();                 // drains the source; true if a button event arrived
  Button button() const;       // most recent button
  bool pressed(Button b) const;
  bool up() const; bool down() const; bool left() const;
  bool right() const; bool ok() const; bool stop() const;
};
```

Implementation: `poll()` loops while `source.read(button)` reports an event, keeping the last one; the stored button persists until another event or an explicit stop, so "hold direction" style apps work without the car stopping between packets. `stop()` is true when the stored button is `None`. `read()` distinguishes "no data" (returns false) from the stop event (`out = Button::None`, returns true). Non-blocking; no debounce needed for character transports.

Adding a transport later (IR decoder, ESP32 WiFi bridge speaking the same characters) means writing one new `RemoteSource` subclass; the facade and kid sketches do not change. A WiFi backend is not implemented in this version — on an Uno, WiFi reaches the car through a serial-bridged module, which `SerialRemoteSource` already covers.

### Motors (L298P)

Purpose: two DC motors behind direction-and-speed calls. Speeds are 0–100 so kids never see 0–255.

```cpp
class Motors {
public:
  Motors(uint8_t leftDir1, uint8_t leftDir2, uint8_t leftPwm,
         uint8_t rightDir1, uint8_t rightDir2, uint8_t rightPwm,
         bool invertLeft = false, bool invertRight = false);
  void begin();
  void forward(int speed);     // 0..100
  void backward(int speed);    // 0..100
  void turnLeft(int speed);    // spin in place
  void turnRight(int speed);   // spin in place
  void left(int speed);        // -100..100, negative reverses; for line following
  void right(int speed);
  void stop();
};
```

Implementation: `begin()` sets all six pins `OUTPUT` and stops. One private `drive(channel, int16_t speed)` clamps to −100..100, applies the invert flag, writes `dir1`/`dir2` HIGH/LOW for direction, and writes `analogWrite(pwmPin, map(abs(speed), 0, 100, 0, 255))`. `forward`/`backward` call `drive` with the same sign on both channels; `turnLeft`/`turnRight` use opposite signs; `left`/`right` drive one channel and leave the other alone. Exact pin numbers come from the specific L298P shield's documentation and are set in `Config.h` — do not guess them in code.

### Sonar (HC-SR04)

```cpp
class Sonar {
public:
  Sonar(uint8_t trigPin, uint8_t echoPin);
  void begin();
  int distanceCm();            // -1 when no echo
};
```

Implementation: `begin()` sets trig `OUTPUT`, echo `INPUT`, both LOW. `distanceCm()` pulls trig HIGH for 10 µs, then `pulseIn(echo, HIGH, 25000UL)`; converts microseconds with `duration * 0.0343f / 2` to whole centimetres, returns `-1` on timeout. Uses `pulseIn`, which blocks for the echo duration; callers should not measure more often than about every 60 ms or echoes overlap.

### LineFollower (three digital inputs)

```cpp
class LineFollower {
public:
  LineFollower(uint8_t leftPin, uint8_t centerPin, uint8_t rightPin,
               bool activeLow = true);
  void begin();
  void read();                 // samples all three inputs
  bool left() const; bool center() const; bool right() const;
  bool any() const;            // true if any sensor sees the line
};
```

Implementation: `read()` does three `digitalRead` calls into a cached bool set, XORed with the active level. `left()`/`center()`/`right()` return the cached value meaning "line detected". `activeLow` defaults to true because most line modules pull LOW over black tape; the teacher flips it in `Config.h` for modules that do the opposite.

### ServoMotor

```cpp
class ServoMotor {
public:
  explicit ServoMotor(uint8_t pin);
  void begin();
  void to(int degrees);        // clamped to 0..180
};
```

Implementation: holds an Arduino `Servo` instance; `begin()` attaches the pin; `to()` clamps and calls `write()`. Named `ServoMotor` so it does not collide with the Arduino `Servo` type. A car with two servos declares two objects, or a small fixed array in the sketch — the library does not impose a servo count. Uses Timer1; see platform constraints.

## Config.h

```cpp
namespace Config {
  // Remote
  constexpr unsigned long REMOTE_BAUD = 9600;

  // Motors (L298P shield pins — fill from shield documentation)
  constexpr uint8_t MOTOR_L_DIR1 = 0, MOTOR_L_DIR2 = 0, MOTOR_L_PWM = 0;
  constexpr uint8_t MOTOR_R_DIR1 = 0, MOTOR_R_DIR2 = 0, MOTOR_R_PWM = 0;
  constexpr bool MOTOR_L_INVERT = false, MOTOR_R_INVERT = false;

  // Sonar
  constexpr uint8_t SONAR_TRIG = 0, SONAR_ECHO = 0;

  // Line follower
  constexpr uint8_t LINE_L = 0, LINE_C = 0, LINE_R = 0;
  constexpr bool LINE_ACTIVE_LOW = true;
}
```

## Left open

- Real pin assignments for the L298P shield, sonar, and line sensors: the owner fills these from the hardware in hand. Placeholder `0` values in `Config.h` are intentional until then.
- License for the public repo.
- Whether `Motors` should also expose `forwardLeft`/`forwardRight` arcs; not needed for the first lessons.
