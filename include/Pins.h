#ifndef H2_ROVER_PROJECT_PINS_H
#define H2_ROVER_PROJECT_PINS_H

#include <bsp_pin_cfg.h>
#include <api/Common.h>

/**
 * @brief Pin assignments for every device
 */
namespace Pins
{
    constexpr pin_size_t TURBIDITY_SENSOR = A1;
    constexpr pin_size_t TEMPERATURE_SENSOR = 2;

    constexpr pin_size_t RIGHT_MOTOR_INPUT1 = 7;
    constexpr pin_size_t RIGHT_MOTOR_INPUT2 = 8;
    constexpr pin_size_t RIGHT_MOTOR_PWM = 9;

    constexpr pin_size_t LEFT_MOTOR_INPUT1 = 5;
    constexpr pin_size_t LEFT_MOTOR_INPUT2 = 4;
    constexpr pin_size_t LEFT_MOTOR_PWM = 3;

    constexpr pin_size_t MOTOR_STANDBY = 6;

    constexpr pin_size_t BUTTON = 12;
}

#endif //H2_ROVER_PROJECT_PINS_H
