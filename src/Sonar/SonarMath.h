#pragma once

// Converts an HC-SR04 echo pulse width in microseconds to whole centimetres,
// rounded to nearest (speed of sound 343 m/s). A zero duration means the echo
// timed out; returns -1 so callers can tell "nothing there" from "0 cm".
inline int sonarDurationToCm(unsigned long durationUs) {
  if (durationUs == 0) return -1;
  return static_cast<int>((durationUs * 343UL + 10000UL) / 20000UL);
}
