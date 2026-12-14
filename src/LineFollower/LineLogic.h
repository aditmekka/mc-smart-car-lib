#pragma once

// rawLevel is a digitalRead() result (0 = LOW, 1 = HIGH).
// activeLow sensors pull LOW when they see the line (the common module wiring).
inline bool lineSensorSeesLine(int rawLevel, bool activeLow) {
  return activeLow ? (rawLevel == 0) : (rawLevel == 1);
}
