#ifndef H2_ROVER_PROJECT_TURBIDITYSENSOR_H
#define H2_ROVER_PROJECT_TURBIDITYSENSOR_H

#include "Arduino.h"


class TurbiditySensor
{
public:
    TurbiditySensor(uint8_t pin);

    float readTurbidity() const;
    float readAveragedTurbidity() const;

private:
    // for taking averages of readings
    static constexpr uint8_t  AVERAGE_READINGS_COUNT = 100;
    static constexpr uint8_t  MIDDLE_READINGS_COUNT = 30; // # of readings taken from middle
    static constexpr uint16_t AVERAGE_READING_INTERVAL_MS = 50;

    static constexpr uint8_t TRIM_COUNT = (AVERAGE_READINGS_COUNT - MIDDLE_READINGS_COUNT) / 2;

    uint8_t _pin;

};


#endif //H2_ROVER_PROJECT_TURBIDITYSENSOR_H
