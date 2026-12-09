#ifndef H2_ROVER_PROJECT_TURBIDITYSENSOR_H
#define H2_ROVER_PROJECT_TURBIDITYSENSOR_H

#include "Arduino.h"


/**
 * @brief Reads water turbidity from an analog sensor and converts it to NTU
 */
class TurbiditySensor
{
public:
    TurbiditySensor(uint8_t pin);

    /**
     * @returns A turbidity reading
     */
    float getReading();

private:
    uint8_t _pin;

};


#endif //H2_ROVER_PROJECT_TURBIDITYSENSOR_H
