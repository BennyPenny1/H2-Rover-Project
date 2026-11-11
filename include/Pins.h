#ifndef H2_ROVER_PROJECT_PINS_H
#define H2_ROVER_PROJECT_PINS_H

#include <cstdint>

namespace Pins
{
    constexpr pin_size_t TEMPERATURE_SENSOR = 2;

    constexpr pin_size_t RIGHT_MOTOR_INPUT1 = 8;
    constexpr pin_size_t RIGHT_MOTOR_INPUT2 = 9;
    constexpr pin_size_t RIGHT_MOTOR_PWM = 10;

    constexpr pin_size_t LEFT_MOTOR_INPUT1 = 5;
    constexpr pin_size_t LEFT_MOTOR_INPUT2 = 4;
    constexpr pin_size_t LEFT_MOTOR_PWM = 3;

    constexpr pin_size_t MOTOR_STANDBY = 6;
}

#endif //H2_ROVER_PROJECT_PINS_H
