#ifndef H2_ROVER_PROJECT_COLORSENSOR_H
#define H2_ROVER_PROJECT_COLORSENSOR_H

#include <Adafruit_TCS34725.h>
#include "Color.h"

class ColorSensor
{
public:
    ColorSensor();

    /**
     * @brief Configures the pin and the color sensor
     *
     * Must call this before reading from the sensor
     */
    bool begin();

    /**
     * @returns A color reading
     */
    RawRgbc getReading();

    /// How long the sensor collects the color sample
    static const uint16_t INTEGRATION_TIME_MS = TCS34725_INTEGRATIONTIME_50MS;

private:
    Adafruit_TCS34725 _colorSensor;
    bool _begun = false;
};


#endif //H2_ROVER_PROJECT_COLORSENSOR_H
