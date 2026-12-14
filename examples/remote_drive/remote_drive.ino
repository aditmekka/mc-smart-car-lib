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
