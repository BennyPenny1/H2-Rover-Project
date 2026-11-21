#ifndef H2_ROVER_PROJECT_MOTORCONTROL_H
#define H2_ROVER_PROJECT_MOTORCONTROL_H

#include "Arduino.h"
#include "Motor.h"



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
