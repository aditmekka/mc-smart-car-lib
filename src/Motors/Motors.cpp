#include "Motors.h"

#include "MotorMath.h"

Motors::Motors(uint8_t leftDir1, uint8_t leftDir2, uint8_t leftPwm,
               uint8_t rightDir1, uint8_t rightDir2, uint8_t rightPwm,
               bool invertLeft, bool invertRight)
    : left_{leftDir1, leftDir2, leftPwm, invertLeft},
      right_{rightDir1, rightDir2, rightPwm, invertRight} {}

void Motors::begin() {
  const Channel* channels[2] = {&left_, &right_};
  for (uint8_t i = 0; i < 2; i++) {
    pinMode(channels[i]->dir1, OUTPUT);
    pinMode(channels[i]->dir2, OUTPUT);
    pinMode(channels[i]->pwm, OUTPUT);
  }
  stop();
}

void Motors::drive(const Channel& channel, int speed) {
  MotorOutput out = computeMotorOutput(speed, channel.invert);
  digitalWrite(channel.dir1, out.dir1High ? HIGH : LOW);
  digitalWrite(channel.dir2, out.dir2High ? HIGH : LOW);
  analogWrite(channel.pwm, out.pwm);
}

void Motors::forward(int speed) {
  drive(left_, speed);
  drive(right_, speed);
}

void Motors::backward(int speed) {
  drive(left_, -speed);
  drive(right_, -speed);
}

void Motors::turnLeft(int speed) {
  drive(left_, -speed);
  drive(right_, speed);
}

void Motors::turnRight(int speed) {
  drive(left_, speed);
  drive(right_, -speed);
}

void Motors::left(int speed) { drive(left_, speed); }

void Motors::right(int speed) { drive(right_, speed); }

void Motors::stop() {
  drive(left_, 0);
  drive(right_, 0);
}
