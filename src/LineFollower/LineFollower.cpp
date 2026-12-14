#include "LineFollower.h"

#include "LineLogic.h"

LineFollower::LineFollower(uint8_t leftPin, uint8_t centerPin, uint8_t rightPin,
                           bool activeLow)
    : pins_{leftPin, centerPin, rightPin},
      activeLow_(activeLow),
      seen_{false, false, false} {}

void LineFollower::begin() {
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(pins_[i], INPUT);
  }
}

void LineFollower::read() {
  for (uint8_t i = 0; i < 3; i++) {
    seen_[i] = lineSensorSeesLine(digitalRead(pins_[i]), activeLow_);
  }
}

bool LineFollower::left() const { return seen_[0]; }
bool LineFollower::center() const { return seen_[1]; }
bool LineFollower::right() const { return seen_[2]; }
bool LineFollower::any() const { return seen_[0] || seen_[1] || seen_[2]; }
