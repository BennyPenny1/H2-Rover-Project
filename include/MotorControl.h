#ifndef H2_ROVER_PROJECT_MOTORCONTROL_H
#define H2_ROVER_PROJECT_MOTORCONTROL_H

#include <cstdint>
#include "Arduino.h"
#include "Motor.h"

namespace MotorPwm
{
    constexpr uint8_t STRAIGHT_PWM = 50;
    constexpr uint8_t TURN_PWM = 75;

    constexpr float STRAIGHT_OBSTACLE_MULTIPLIER = 2.0;
    constexpr float TURN_OBSTACLE_MULTIPLIER = 1.5;
}

namespace MotorTiming
{
    constexpr uint16_t FORWARD_STEP_MS = 40; // going straight forward
    constexpr uint16_t ARC_STEP_MS = 40; // forward arc while making a turning adjustment
    constexpr uint16_t PIVOT_STEP_MS = 40; // turning in place
    constexpr uint16_t SETTLE_MS = 10; // time it takes for rover to stop rolling
}

static_assert(MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER <= 255,
              "Terrain straight PWM exceeds 255");
static_assert(MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER <= 255,
              "Terrain turn PWM exceeds 255");

class MotorControl
{
public:
    MotorControl(Motor& right, Motor& left, uint8_t standby);
    void begin();

    void forward(uint8_t rightPwm, uint8_t leftPwm);
    void backward(uint8_t rightPwm, uint8_t leftPwm);
    void right(uint8_t pwm);
    void left(uint8_t pwm);
    void stop();

    void arm();
    void disarm();
    bool isArmed() const;

private:
    Motor &_rightMotor, _leftMotor;
    uint8_t _standbyPin;
    bool _isArmed = false;
};


#endif //H2_ROVER_PROJECT_MOTORCONTROL_H
