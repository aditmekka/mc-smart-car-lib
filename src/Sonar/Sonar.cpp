#include "Sonar.h"

#include "SonarMath.h"

namespace {
constexpr unsigned long ECHO_TIMEOUT_US = 25000UL;
}

Sonar::Sonar(uint8_t trigPin, uint8_t echoPin)
    : trigPin_(trigPin), echoPin_(echoPin) {}

void Sonar::begin() {
  pinMode(trigPin_, OUTPUT);
  pinMode(echoPin_, INPUT);
  digitalWrite(trigPin_, LOW);
  digitalWrite(echoPin_, LOW);
}

int Sonar::distanceCm() {
  digitalWrite(trigPin_, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin_, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin_, LOW);

  unsigned long duration = pulseIn(echoPin_, HIGH, ECHO_TIMEOUT_US);
  return sonarDurationToCm(duration);
}
