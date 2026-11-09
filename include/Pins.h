#ifndef H2_ROVER_PROJECT_PINS_H
#define H2_ROVER_PROJECT_PINS_H

#include <cstdint>

namespace Pins
{
    constexpr uint8_t TEMPERATURE_SENSOR = 10;

    constexpr uint8_t RIGHT_MOTOR_INPUT1 = 2;
    constexpr uint8_t RIGHT_MOTOR_INPUT2 = 4;
    constexpr uint8_t RIGHT_MOTOR_PWM = 3;

    constexpr uint8_t LEFT_MOTOR_INPUT1 = 7;
    constexpr uint8_t LEFT_MOTOR_INPUT2 = 8;
    constexpr uint8_t LEFT_MOTOR_PWM = 9;

    constexpr uint8_t MOTOR_STANDBY = 6;
}

#endif //H2_ROVER_PROJECT_PINS_H
