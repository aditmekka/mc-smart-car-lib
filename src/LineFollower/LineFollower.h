#pragma once

#include <Arduino.h>

// Three digital line sensors: left, centre, right.
// Call read() each loop, then ask left()/center()/right().
class LineFollower {
public:
  LineFollower(uint8_t leftPin, uint8_t centerPin, uint8_t rightPin,
               bool activeLow = true);

  void begin();
  void read();
  bool left() const;
  bool center() const;
  bool right() const;
  bool any() const;

private:
  uint8_t pins_[3];
  bool activeLow_;
  bool seen_[3];
};
