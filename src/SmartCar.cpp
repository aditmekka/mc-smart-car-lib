#include "SmartCar.h"

namespace {
SerialRemoteSource defaultRemoteSource(Serial, Config::REMOTE_BAUD);
}

Remote remote(defaultRemoteSource);

Motors motors(Config::MOTOR_L_DIR1, Config::MOTOR_L_DIR2, Config::MOTOR_L_PWM,
              Config::MOTOR_R_DIR1, Config::MOTOR_R_DIR2, Config::MOTOR_R_PWM,
              Config::MOTOR_L_INVERT, Config::MOTOR_R_INVERT);

Sonar sonar(Config::SONAR_TRIG, Config::SONAR_ECHO);

LineFollower line(Config::LINE_L, Config::LINE_C, Config::LINE_R,
                  Config::LINE_ACTIVE_LOW);
