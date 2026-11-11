#ifndef H2_ROVER_PROJECT_MOTOR_H
#define H2_ROVER_PROJECT_MOTOR_H

#include <Arduino.h>

class Motor
{
public:
    Motor(pin_size_t in1, pin_size_t in2, pin_size_t pwm);
    void begin();

    void forward(uint8_t speed);
    void backward(uint8_t speed);
    void stop();

private:
    void drive(uint8_t input1_state, uint8_t input2_state, uint8_t speed);
    pin_size_t _input1Pin, _input2Pin, _pwmPin;
};

#endif //H2_ROVER_PROJECT_MOTOR_H
