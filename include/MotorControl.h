#ifndef H2_ROVER_PROJECT_MOTORCONTROL_H
#define H2_ROVER_PROJECT_MOTORCONTROL_H

#include "Arduino.h"
#include "Motor.h"

namespace MotorPwm
{
    constexpr uint8_t STRAIGHT_PWM = 60;
    constexpr uint8_t TURN_PWM = 75;

    constexpr float STRAIGHT_OBSTACLE_MULTIPLIER = 1.75;
    constexpr float TURN_OBSTACLE_MULTIPLIER = 1.75;
}

namespace MotorTiming
{
    constexpr uint16_t STRAIGHT_STEP_MS = 300; // going straight forward
    constexpr uint16_t ARC_STEP_MS = 300; // forward arc while making a turning adjustment
    constexpr uint16_t PIVOT_STEP_MS = 300; // turning in place
    constexpr uint16_t SETTLE_MS = 100; // time it takes for rover to stop rolling
}

static_assert(MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER <= 255,
              "Terrain straight PWM exceeds 255");
static_assert(MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER <= 255,
              "Terrain turn PWM exceeds 255");

class MotorControl
{
public:
    MotorControl(Motor& right, Motor& left, pin_size_t standby);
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
    pin_size_t _standbyPin;
    bool _isArmed = false;
};


#endif //H2_ROVER_PROJECT_MOTORCONTROL_H
