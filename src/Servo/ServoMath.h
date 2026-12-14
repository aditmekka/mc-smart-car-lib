#pragma once

inline int clampServoAngle(int degrees) {
  if (degrees < 0) return 0;
  if (degrees > 180) return 180;
  return degrees;
}
