#include "../../include/motors/Motor.h"

Motor::Motor(pin_size_t input1Pin, pin_size_t input2Pin, pin_size_t pwmPin)
    : _input1Pin(input1Pin), _input2Pin(input2Pin), _pwmPin(pwmPin)
{
}

void Motor::begin()
{
    pinMode(_input1Pin, OUTPUT);
    pinMode(_input2Pin, OUTPUT);
    pinMode(_pwmPin, OUTPUT);
}

void Motor::forward(uint8_t speed)
{
    drive(HIGH, LOW, speed);
}

void Motor::backward(uint8_t speed)
{
    drive(LOW, HIGH, speed);
}

void Motor::stop()
{
    drive(LOW, LOW, 0);
}

void Motor::drive(uint8_t input1_state, uint8_t input2_state, uint8_t speed)
{
    digitalWrite(_input1Pin, input1_state);
    digitalWrite(_input2Pin, input2_state);
    analogWrite(_pwmPin, speed);
}
