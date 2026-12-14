#pragma once

#include "Config/Config.h"
#include "LineFollower/LineFollower.h"
#include "Motors/Motors.h"
#include "Remote/Remote.h"
#include "Remote/RemoteButton.h"
#include "Remote/SerialRemoteSource.h"
#include "Servo/ServoMotor.h"
#include "Sonar/Sonar.h"

// Default instances wired from Config.h. Servos are declared in the sketch.
extern Remote remote;
extern Motors motors;
extern Sonar sonar;
extern LineFollower line;
