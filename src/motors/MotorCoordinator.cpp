#include "../../include/motors/MotorCoordinator.h"

#include "../../.pio/libdeps/temperature_sensor_test/ArduinoLog/ArduinoLog.h"

MotorCoordinator::MotorCoordinator(Motor& right, Motor& left, uint8_t standbyPin)
    : _rightMotor(right), _leftMotor(left), _standbyPin(standbyPin)
{
}

void MotorCoordinator::begin()
{
    if (_begun)
    {
        return;
    }
    _begun = true;
    pinMode(_standbyPin, OUTPUT);
    _rightMotor.begin();
    _leftMotor.begin();
    disarm();
}

void MotorCoordinator::forward(uint8_t rightPwm, uint8_t leftPwm)
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }
    _rightMotor.forward(rightPwm);
    _leftMotor.forward(leftPwm);
}

void MotorCoordinator::right(uint8_t forwardPwm, uint8_t backwardPwm)
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }
    _rightMotor.backward(backwardPwm);
    _leftMotor.forward(forwardPwm);
}

void MotorCoordinator::left(uint8_t forwardPwm, uint8_t backwardPwm)
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }
    _leftMotor.backward(backwardPwm);
    _rightMotor.forward(forwardPwm);
}

void MotorCoordinator::stop()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }
    _rightMotor.stop();
    _leftMotor.stop();
}

void MotorCoordinator::backward(uint8_t rightPwm, uint8_t leftPwm)
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }
    _rightMotor.backward(rightPwm);
    _leftMotor.backward(leftPwm);
}

bool MotorCoordinator::isArmed() const
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return false;
    }
    return _isArmed;
}

void MotorCoordinator::arm()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }

    if (_isArmed)
    {
        return;
    }

    digitalWrite(_standbyPin, HIGH);
    _isArmed = true;
}

void MotorCoordinator::disarm()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return;
    }

    if (!_isArmed)
    {
        return;
    }

    digitalWrite(_standbyPin, LOW);
    _isArmed = false;
}
