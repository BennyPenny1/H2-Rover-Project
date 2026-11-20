#ifndef H2_ROVER_PROJECT_MOTORCONTROL_H
#define H2_ROVER_PROJECT_MOTORCONTROL_H

#include "Arduino.h"
#include "Motor.h"

namespace MotorPwm
{
    constexpr uint8_t STRAIGHT_PWM = 75;
    constexpr uint8_t TURN_PWM = 100;

    constexpr float STRAIGHT_OBSTACLE_MULTIPLIER = 1.75;
    constexpr float TURN_OBSTACLE_MULTIPLIER = 1.1;
}

namespace MotorTiming
{
    constexpr uint16_t STRAIGHT_STEP_MS = 100; // going straight forward
    constexpr uint16_t NUDGE_STEP_MS = 115; // forward nudge while making a turning adjustment
    constexpr uint16_t PIVOT_STEP_MS = 125; // turning in place
    constexpr uint16_t SETTLE_MS = 85; // time it takes for rover to stop rolling
    constexpr uint16_t CREEP_STEP_MS = 65;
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
    void right(uint8_t forwardPwm, uint8_t backwardPwm);
    void left(uint8_t forwardPwm, uint8_t backwardPwm);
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
