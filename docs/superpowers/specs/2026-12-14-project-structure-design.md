# Smart Car Platform — Project Structure Design

Date: 2026-12-14
Status: Approved approach, pending final review

## Intent

A modular smart car that doubles as a learning platform for kids. The library is the teaching surface: kids write sketches themselves by piecing together plain-English calls such as `remote.poll()`, without touching pins, protocols, or driver internals. Teachers set the car up initially; kids then modify and combine calls to do what they want.

This document covers repository and library structure only. The kid-facing API surface (class names, method signatures, return types, config style) is a separate design conversation to follow.

## Goals

- Maximum abstraction at the kid-facing API; the library hides hardware detail.
- One install, one `#include`, one coherent library for Arduino IDE users.
- Day-to-day development in PlatformIO, with no private workbench code in the public library.
- Module folders that are self-contained, so any module can later move to its own repository without changing callers.

## Non-goals

- Publishing modules as separate Arduino libraries today.
- Hardware plug-and-play detection (modules are software-level drivers; the board is fixed).
- Writing the API or any module implementation in this step.

## Anti-goals

- `dev/`, tests, or private experiments committed to the public library repo.
- Modules reaching into each other's internals or sharing globals outside a small config/core layer.
- Anything a kid must configure beyond what the teacher set up.

## Constraints

- Target board: Arduino Uno, PlatformIO `atmelavr`, `framework = arduino`.
- Arduino IDE library format requires `library.properties` at the repo root and code under `src/`. Arduino IDE installs the whole repo folder, so everything committed to the public repo ships to kids.
- PlatformIO project layout requires its own `src/main.cpp`, which must never appear in the public library.

## Approaches considered

**A. One repo, one library, modules as internal folders, dev project inside it.**
Simple, but `dev/` would ship to kids or be gitignored and unversioned. Rejected.

**B. Several independent repos, one library per module.**
Maximum reuse, but kids must install 4–6 libraries and versions drift. Rejected for now; kept as a later evolution path via the module-isolation rule.

**C. Monorepo with separately installable packages plus an umbrella library.**
Best of both eventually, but Arduino IDE does not resolve dependencies, so kids still install several libraries. Rejected until a module has outside users.

**Chosen: two repos side by side, no submodules.**

- Public `mc-smart-car-lib`: pure library, exactly the Arduino library format.
- Private `smart-car-dev`: a normal PlatformIO project that consumes the public library by local path.

## Design

Workspace layout:

```
smartcar-all/
  mc-smart-car-lib/            ← public repo = Arduino library root
    library.properties
    keywords.txt
    src/
      SmartCar.h               ← the single include kids write
      Config/                  ← pins and board settings, shared by modules
      Remote/                  ← IR remote driver behind remote.poll()
      Motors/                  ← drive/motor control
      Sensors/                 ← line sensor, ultrasonic, etc.
    examples/                  ← one sketch per lesson (compile-checked contract)
    docs/                      ← including this spec
  smart-car-dev/               ← private repo = PlatformIO workbench
    platformio.ini
    src/main.cpp
    test/
```

Rules:

- The public repo contains only library code, examples, docs, and library metadata. No dev harness, no tests, no notes.
- Each module folder is self-contained. Modules may depend only on `Config` and standard Arduino APIs; no module includes another module's internal headers.
- `SmartCar.h` is the umbrella header; examples include only `SmartCar.h`.
- The dev repo's `platformio.ini` declares the library as `lib_deps = symlink://../mc-smart-car-lib`, so edits to the public library are picked up on the next build.
- Release verification: temporarily point `lib_deps` at the public repo's git URL at a tag, build `examples/`, then restore the local path.

## Left to the builder

- Concrete contents of `library.properties` (name, version `0.1.0`, author, maintainer, URL, sentence) and `keywords.txt` entries.
- Exact `Config` structure and how pin assignments are expressed.
- Whether to add CI now or after the first API exists.
- License file for the public repo (owner's call).
