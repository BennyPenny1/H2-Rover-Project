#ifndef H2_ROVER_PROJECT_TURBIDITYSENSOR_H
#define H2_ROVER_PROJECT_TURBIDITYSENSOR_H

#include <cstdint>
#include "Arduino.h"


class TurbiditySensor
{
public:
    TurbiditySensor(uint8_t pin);

    float readTurbidity();

private:
    uint8_t _pin;
};


#endif //H2_ROVER_PROJECT_TURBIDITYSENSOR_H
