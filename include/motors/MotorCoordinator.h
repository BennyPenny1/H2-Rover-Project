#ifndef H2_ROVER_PROJECT_MOTORCONTROL_H
#define H2_ROVER_PROJECT_MOTORCONTROL_H

#include "Arduino.h"
#include "Motor.h"


/**
 * @brief Coordinates the movement of both motors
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
     * @brief Drives both motors for a fixed time, then stops
     *
     * @param leftPwm  Left motor pwm, -255 (full reverse) to 255 (full forward)
     * @param rightPwm Right motor pwm, -255 (full reverse) to 255 (full forward)
     * @param timeMs How long to drive for, if 0, drive indefinitely
     */
    void drive(int16_t leftPwm, int16_t rightPwm, uint16_t timeMs = 0);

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
    Motor& _rightMotor;
    Motor& _leftMotor;
    pin_size_t _standbyPin;
    bool _isArmed = false;
};


#endif //H2_ROVER_PROJECT_MOTORCONTROL_H
