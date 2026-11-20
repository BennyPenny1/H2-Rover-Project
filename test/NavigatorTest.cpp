#include <Arduino.h>

#include "ArduinoLog.h"
#include "Pins.h"
#include "Navigator.h"

ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorControl motorControl(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Navigator navigator(motorControl, colorSensor);

void setup() {
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    colorSensor.begin();
    motorControl.begin();
    motorControl.arm();
}

void loop() {
    navigator.travelLine(Color::Green, Color::Pink, Color::Blue);
    Log.infoln("Reached destination");
    while (true)
    {
        delay(500);
    }
}
