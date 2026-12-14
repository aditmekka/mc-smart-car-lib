#include "ServoMotor.h"

#include "ServoMath.h"

ServoMotor::ServoMotor(uint8_t pin) : pin_(pin) {}

void ServoMotor::begin() { servo_.attach(pin_); }

void ServoMotor::to(int degrees) { servo_.write(clampServoAngle(degrees)); }
