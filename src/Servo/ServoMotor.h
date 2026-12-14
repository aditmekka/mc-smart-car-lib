#pragma once

#include <Arduino.h>
#include <Servo.h>

// Thin wrapper over the Arduino Servo library. Angles are clamped to 0..180.
// Uses Timer1, so PWM on D9 and D10 is unavailable while attached.
class ServoMotor {
public:
  explicit ServoMotor(uint8_t pin);

  void begin();
  void to(int degrees);

private:
  uint8_t pin_;
  Servo servo_;
};
