#pragma once

#include <stdint.h>

struct MotorOutput {
  bool dir1High;
  bool dir2High;
  uint8_t pwm;
};

// speed is -100..100 (clamped). Positive is forward: dir1 HIGH, dir2 LOW.
// invert swaps direction without changing pwm. Zero leaves both dir pins LOW.
inline MotorOutput computeMotorOutput(int speed, bool invert) {
  if (speed > 100) speed = 100;
  if (speed < -100) speed = -100;
  if (invert) speed = -speed;

  MotorOutput out;
  out.dir1High = speed > 0;
  out.dir2High = speed < 0;
  int magnitude = speed < 0 ? -speed : speed;
  out.pwm = static_cast<uint8_t>((magnitude * 255 + 50) / 100);
  return out;
}
