#include "../../include/motors/MotorCoordinator.h"

#include "../../.pio/libdeps/temperature_sensor_test/ArduinoLog/ArduinoLog.h"

MotorCoordinator::MotorCoordinator(Motor& right, Motor& left, uint8_t standbyPin)
    : _rightMotor(right), _leftMotor(left), _standbyPin(standbyPin)
{
}

void MotorCoordinator::begin()
{
    pinMode(_standbyPin, OUTPUT);
    _rightMotor.begin();
    _leftMotor.begin();
    disarm();
}

void MotorCoordinator::drive(int16_t leftPwm, int16_t rightPwm, uint16_t timeMs)
{
    leftPwm  = constrain(leftPwm,  -255, 255);
    rightPwm = constrain(rightPwm, -255, 255);

    if (leftPwm > 0)
    {
        _leftMotor.forward(leftPwm);
    }
    else
    {
        _leftMotor.backward(rightPwm);
    }

    if (rightPwm > 0)
    {
        _rightMotor.forward(rightPwm);
    }
    else
    {
        _rightMotor.backward(leftPwm);
    }

    delay(timeMs);
    stop();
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
