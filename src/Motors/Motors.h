#pragma once

#include <Arduino.h>

// Two DC motors behind an L298P-style dual H-bridge.
// Direction calls take speed 0..100; per-wheel calls take -100..100.
class Motors {
public:
  Motors(uint8_t leftDir1, uint8_t leftDir2, uint8_t leftPwm,
         uint8_t rightDir1, uint8_t rightDir2, uint8_t rightPwm,
         bool invertLeft = false, bool invertRight = false);

  void begin();
  void forward(int speed);
  void backward(int speed);
  void turnLeft(int speed);
  void turnRight(int speed);
  void left(int speed);
  void right(int speed);
  void stop();

private:
  struct Channel {
    uint8_t dir1;
    uint8_t dir2;
    uint8_t pwm;
    bool invert;
  };

  void drive(const Channel& channel, int speed);

  Channel left_;
  Channel right_;
};
