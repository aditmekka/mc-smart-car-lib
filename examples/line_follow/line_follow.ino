#include <SmartCar.h>

void setup() {
  motors.begin();
  line.begin();
}

void loop() {
  line.read();

  if (line.center())      motors.forward(50);
  else if (line.left())   motors.turnLeft(40);
  else if (line.right())  motors.turnRight(40);
  else                    motors.stop();
}
