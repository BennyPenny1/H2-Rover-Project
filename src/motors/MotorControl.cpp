#include "../../include/motors/MotorControl.h"

MotorControl::MotorControl(Motor& right, Motor& left, uint8_t standbyPin)
    : _rightMotor(right), _leftMotor(left), _standbyPin(standbyPin)
{
}

void MotorControl::begin()
{
    pinMode(_standbyPin, OUTPUT);
    _rightMotor.begin();
    _leftMotor.begin();
    disarm();
}

void MotorControl::forward(uint8_t rightPwm, uint8_t leftPwm)
{
    _rightMotor.forward(rightPwm);
    _leftMotor.forward(leftPwm);
}

void MotorControl::right(uint8_t forwardPwm, uint8_t backwardPwm)
{
    _rightMotor.backward(backwardPwm);
    _leftMotor.forward(forwardPwm);
}

void MotorControl::left(uint8_t forwardPwm, uint8_t backwardPwm)
{
    _leftMotor.backward(backwardPwm);
    _rightMotor.forward(forwardPwm);
}

void MotorControl::stop()
{
    _rightMotor.stop();
    _leftMotor.stop();
}

void MotorControl::backward(uint8_t rightPwm, uint8_t leftPwm)
{
    _rightMotor.backward(rightPwm);
    _leftMotor.backward(leftPwm);
}

bool MotorControl::isArmed() const
{
    return _isArmed;
}

void MotorControl::arm()
{
    if (_isArmed)
    {
        return;
    }

    digitalWrite(_standbyPin, HIGH);
    _isArmed = true;
}

void MotorControl::disarm()
{
    if (!_isArmed)
    {
        return;
    }

    digitalWrite(_standbyPin, LOW);
    _isArmed = false;
}
