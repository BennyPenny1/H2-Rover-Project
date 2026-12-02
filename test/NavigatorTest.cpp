#include <Arduino.h>

#include "ArduinoLog.h"
#include "Pins.h"
#include "Navigator.h"

ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorCoordinator motorCoordinator(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Navigator navigator(motorCoordinator, colorSensor);

void setup() {
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    colorSensor.begin();
    motorCoordinator.begin();
    motorCoordinator.arm();
}

void loop() {
    Log.infoln("Travelling terrain segment");

    navigator.setTerrainMode(true);
    navigator.straightUntil(ColorMatching::White);

    Log.infoln("Finished");

    motorCoordinator.stop();
    motorCoordinator.disarm();
}
