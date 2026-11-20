#include <Arduino.h>

#include "ArduinoLog.h"
#include "../../include/motors/Motor.h"
#include "../../include/motors/MotorControl.h"
#include "Pins.h"

Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorControl motorControl(rightMotor, leftMotor, Pins::MOTOR_STANDBY);

constexpr uint8_t ITERATIONS = 5;
bool terrain = false;

const uint8_t straightPwm = terrain
                                ? MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER
                                : MotorPwm::STRAIGHT_PWM;

const uint8_t turnPwm = terrain ? MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER : MotorPwm::TURN_PWM;


void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    motorControl.begin();
}

void loop()
{
    motorControl.arm();

    Log.infoln("Going forward");
    for (int i = 0; i < ITERATIONS; i++)
    {
        motorControl.forward(straightPwm,straightPwm);
        delay(MotorTiming::STRAIGHT_STEP_MS);
        motorControl.stop();
        delay(MotorTiming::SETTLE_MS);
    }
    delay(500);

    Log.infoln("Going backward");
    for (int i = 0; i < ITERATIONS; i++)
    {
        motorControl.backward(straightPwm, straightPwm);
        delay(MotorTiming::STRAIGHT_STEP_MS);
        motorControl.stop();
        delay(MotorTiming::SETTLE_MS);
    }
    delay(500);

    Log.infoln("Pivoting right");
    for (int i = 0; i < ITERATIONS; i++)
    {
        motorControl.right(turnPwm, turnPwm);
        delay(MotorTiming::PIVOT_STEP_MS);
        motorControl.stop();
        delay(MotorTiming::SETTLE_MS);
    }
    delay(500);

    Log.infoln("Pivoting left");
    for (int i = 0; i < ITERATIONS; i++)
    {
        motorControl.left(turnPwm, turnPwm);
        delay(MotorTiming::PIVOT_STEP_MS);
        motorControl.stop();
        delay(MotorTiming::SETTLE_MS);
    }
    delay(500);

    Log.infoln("Nudging right");
    for (int i = 0; i < ITERATIONS; i++)
    {
        motorControl.forward(straightPwm, turnPwm);
        delay(MotorTiming::NUDGE_STEP_MS);
        motorControl.stop();
        delay(MotorTiming::SETTLE_MS);
    }
    delay(500);

    Log.infoln("Nudging left");
    for (int i = 0; i < ITERATIONS; i++)
    {
        motorControl.forward(turnPwm, straightPwm);
        delay(MotorTiming::NUDGE_STEP_MS);
        motorControl.stop();
        delay(MotorTiming::SETTLE_MS);
    }
    delay(500);

    motorControl.disarm();
    Log.infoln("Finished");
    delay(500);
}
