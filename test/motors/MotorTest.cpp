#include <Arduino.h>

#include "ArduinoLog.h"
#include "Navigator.h"
#include "Pins.h"
#include "motors/MotorControl.h"

constexpr bool rightMotor = true;

constexpr pin_size_t in1 = rightMotor ? Pins::RIGHT_MOTOR_INPUT1 : Pins::LEFT_MOTOR_INPUT1;
constexpr pin_size_t in2 = rightMotor ? Pins::RIGHT_MOTOR_INPUT2 : Pins::LEFT_MOTOR_INPUT2;
constexpr pin_size_t pwm = rightMotor ? Pins::RIGHT_MOTOR_PWM : Pins::LEFT_MOTOR_PWM;

Motor motor(in1, in2, pwm);

void setup()
{
    motor.begin();

    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
    pinMode(Pins::MOTOR_STANDBY, OUTPUT);
    digitalWrite(Pins::MOTOR_STANDBY, HIGH);

    delay(2000);
}


void loop()
{
    Log.infoln("FORWARD");
    motor.forward(MotorPwm::STRAIGHT_PWM);
    delay(2000);


    Log.infoln("BACKWARD");
    motor.backward(MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER);
    delay(2000);

    Log.infoln("BRAKE");
    motor.stop();
    delay(2000);


    Log.noticeln("Cycle complete — repeating...");
    delay(3000);
}
