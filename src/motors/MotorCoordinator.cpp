#include "motors/MotorCoordinator.h"

MotorCoordinator::MotorCoordinator(Motor& right, Motor& left, pin_size_t standbyPin)
    : _rightMotor(right), _leftMotor(left), _standbyPin(standbyPin)
{
}

void MotorCoordinator::begin()
{
    pinMode(_standbyPin, OUTPUT);
    _rightMotor.begin();
    _leftMotor.begin();
    digitalWrite(_standbyPin, LOW);
    _isArmed = false;
}

void MotorCoordinator::drive(int16_t leftPwm, int16_t rightPwm, uint16_t timeMs)
{
    leftPwm  = constrain(leftPwm,  -255, 255);
    rightPwm = constrain(rightPwm, -255, 255);

    if (leftPwm > 0)
    {
        _leftMotor.forward(leftPwm);
    }
    else if (leftPwm < 0)
    {
        _leftMotor.backward(-leftPwm);
    }
    else
    {
        _leftMotor.stop();
    }

    if (rightPwm > 0)
    {
        _rightMotor.forward(rightPwm);
    }
    else if (rightPwm < 0)
    {
        _rightMotor.backward(-rightPwm);
    }
    else
    {
        _rightMotor.stop();
    }

    if (timeMs > 0)
    {
        delay(timeMs);
        stop();
    }
}

void MotorCoordinator::stop()
{
    _leftMotor.stop();
    _rightMotor.stop();
}

bool MotorCoordinator::isArmed() const
{
    return _isArmed;
}

void MotorCoordinator::arm()
{
    if (_isArmed)
    {
        return;
    }

    digitalWrite(_standbyPin, HIGH);
    _isArmed = true;
}

void MotorCoordinator::disarm()
{
    if (!_isArmed)
    {
        return;
    }

    digitalWrite(_standbyPin, LOW);
    _isArmed = false;
}
