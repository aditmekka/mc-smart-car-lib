#pragma once

#include <stdint.h>

// Board wiring for the default global objects. Fill the pin values from your
// hardware before flashing. Placeholder 0 means "not assigned yet".
namespace Config {

// Remote (HC-05 on hardware Serial by default; teacher starts it in remote.begin()).
constexpr unsigned long REMOTE_BAUD = 9600;

// Motors — L298P shield: direction pin pair and PWM (enable) pin per channel.
constexpr uint8_t MOTOR_L_DIR1 = 0;
constexpr uint8_t MOTOR_L_DIR2 = 0;
constexpr uint8_t MOTOR_L_PWM  = 0;
constexpr uint8_t MOTOR_R_DIR1 = 0;
constexpr uint8_t MOTOR_R_DIR2 = 0;
constexpr uint8_t MOTOR_R_PWM  = 0;
constexpr bool MOTOR_L_INVERT = false;
constexpr bool MOTOR_R_INVERT = false;

// HC-SR04 ultrasonic sensor.
constexpr uint8_t SONAR_TRIG = 0;
constexpr uint8_t SONAR_ECHO = 0;

// Line follower: three digital inputs. Most modules pull LOW over the line.
constexpr uint8_t LINE_L = 0;
constexpr uint8_t LINE_C = 0;
constexpr uint8_t LINE_R = 0;
constexpr bool LINE_ACTIVE_LOW = true;

}  // namespace Config
