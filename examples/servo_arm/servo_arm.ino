#include <SmartCar.h>

// Pin is given by the teacher. Servo uses Timer1: D9/D10 PWM is unavailable.
ServoMotor arm(9);

void setup() {
  arm.begin();
}

void loop() {
  arm.to(0);
  delay(1000);
  arm.to(90);
  delay(1000);
  arm.to(180);
  delay(1000);
}
