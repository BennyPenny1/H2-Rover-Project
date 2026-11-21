#ifndef H2_ROVER_PROJECT_MOTOR_H
#define H2_ROVER_PROJECT_MOTOR_H

#include <Arduino.h>

/**
 * @brief Controls the movement of one motor
 */
class Motor
{
public:
    Motor(pin_size_t in1, pin_size_t in2, pin_size_t pwm);

    /**
     * @brief Configures the pins
     *
     * Must call before attempting to move the motor
     */
    void begin();

    /**
     * @brief Moves the motor forward
     *
     * @param speed pwm of motor
     */
    void forward(uint8_t speed);

    /**
     * @brief Moves the motor backward
     *
     * @param speed pwm of motor
     */
    void backward(uint8_t speed);

    /**
     * @brief Stops the motor
     */
    void stop();

private:
    void _drive(uint8_t input1_state, uint8_t input2_state, uint8_t speed);

    pin_size_t _input1Pin, _input2Pin, _pwmPin;
    bool _begun = false;
};

#endif //H2_ROVER_PROJECT_MOTOR_H
