#pragma once

#include <Arduino.h>

// HC-SR04 ultrasonic rangefinder.
class Sonar {
public:
  Sonar(uint8_t trigPin, uint8_t echoPin);

  void begin();
  // Distance in whole centimetres, or -1 when no echo comes back.
  // Blocks for the echo; wait about 60 ms between calls.
  int distanceCm();

private:
  uint8_t trigPin_;
  uint8_t echoPin_;
};
