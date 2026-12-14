# AGENTS.md — mc-smart-car-lib

Public Arduino library for a kid-facing smart car platform. Everything committed here ships to Arduino IDE users; kids include only `<SmartCar.h>`.

## Read first

- `docs/superpowers/specs/2026-12-14-project-structure-design.md` — repo split and library layout.
- `docs/superpowers/specs/2026-12-14-library-modules-design.md` — API contract, module behavior, constraints.

## Layout rules

- Repo root is the Arduino library root: `library.properties`, `keywords.txt`, `src/`, `examples/`, `docs/`.
- Library code lives only in `src/`. No `main.cpp`, no `test/`, no dev harness, no notes in this repo. The PlatformIO workbench is the sibling repo `../smart-car-dev`.
- `examples/<name>/<name>.ino` are kid-facing lesson sketches. They include only `<SmartCar.h>` and must compile.
- Module folders: `Config/`, `Remote/`, `Motors/`, `Sonar/`, `LineFollower/`, `Servo/`. A module includes only its own headers, `Config/Config.h`, and Arduino core headers — never another module's headers.
- Pin numbers, active levels, inversions, and protocol characters belong in `Config/Config.h` as `constexpr` in `namespace Config`. No `#define` for constants.

## Coding constraints (Arduino Uno)

- C++11 only. No `String`, no heap (`new`/`malloc`), no STL containers, no exceptions, no templates in public APIs.
- Public APIs use plain types (`int`, `bool`, `uint8_t`) and read like English: `motors.forward(70)`, `sonar.distanceCm()`, `line.center()`.
- Speeds are 0–100 for direction calls, −100–100 for per-wheel calls; servo angles 0–180; sonar returns whole cm or `-1`.
- Keep `Servo` on Timer1 in mind: PWM on D9/D10 is unavailable while a servo is attached.

## Verify

No PlatformIO project lives here. Build examples against the library from the sibling workbench, or with:

```
pio ci --lib . --lib ../smart-car-dev/.pio/libdeps/uno/Servo --board uno examples/<name>/<name>.ino
```

The `Servo` library is a dependency (`library.properties` `depends=Servo`, PlatformIO `arduino-libraries/Servo`); the path above is the copy the workbench already downloaded.

If a change touches `Config.h` pins, update the matching constants in the workbench sketch and rebuild there.

## Do not

- Copy workbench code, tests, or private sketches into this repo.
- Commit secrets, local paths, or generated build output.
- Change the kid-facing API without updating the modules spec and the examples.
