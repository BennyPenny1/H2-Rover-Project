#ifndef H2_ROVER_PROJECT_MOTORCONTROL_H
#define H2_ROVER_PROJECT_MOTORCONTROL_H

#include "Arduino.h"
#include "Motor.h"


/**
 * Coordinates the movement of both motors
 */
class MotorCoordinator
{
public:
    MotorCoordinator(Motor& right, Motor& left, pin_size_t standbyPin);

    /**
     * @brief Configures the motor's pins and the standby pin
     *
     * Must call before attempting to move the motors
     */
    void begin();

    /**
     * @breif Moves both motors forward
     *
     * @param rightPwm pwm of the left motor
     * @param leftPwm pwm of the right motor
     */
    void forward(uint8_t rightPwm, uint8_t leftPwm);

    /**
     * @param rightPwm Pwm of the left motor
     * @param leftPwm Pwm of the right motor
     */
    void backward(uint8_t rightPwm, uint8_t leftPwm);

    /**
     * @brief Pivots the motor to the right by moving the motor on the right backwards and the motor on the left forwards
     *
     * @param forwardPwm Pwm of the motor that will go forward (the left motor)
     * @param backwardPwm Pwm of the motor that will go backwards (the right motor)
     */
    void right(uint8_t forwardPwm, uint8_t backwardPwm);

    /**
     * @brief Pivots the motor to the left by moving the motor on the left backwards and the motor on the right forwards
     *
     * @param forwardPwm Pwm of the motor that will go forward (the right motor)
     * @param backwardPwm Pwm of the motor that will go backwards (the left motor)
     */
    void left(uint8_t forwardPwm, uint8_t backwardPwm);

    /**
     * @brief Stops both motors
     */
    void stop();

    /**
     * @brief Sets the standby pin to enabled (powers the motors on)
     */
    void arm();

    /**
     * @brief Sets the standby pin to disabled (powers both motors off)
     */
    void disarm();

    /**
     *
     * @return Whether or not the motor is armed
     */
    bool isArmed() const;

private:
    Motor &_rightMotor, _leftMotor;
    pin_size_t _standbyPin;
    bool _isArmed = false;
    bool _begun = false;
};


#endif //H2_ROVER_PROJECT_MOTORCONTROL_H
