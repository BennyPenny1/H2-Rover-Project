#ifndef H2_ROVER_PROJECT_COLORSENSOR_H
#define H2_ROVER_PROJECT_COLORSENSOR_H

#include <Adafruit_TCS34725.h>
#include "ColorMatching.h"

/**
 * @brief Reads raw RGBC values from the TCS34725 color sensor
 */
class ColorSensor
{
public:
    ColorSensor();

    /**
     * @brief Configures the pin and the color sensor
     *
     * Must call this before reading from the sensor
     *
     * @return True if the sensor was found and initialized successfully
     */
    bool begin();

    /**
     * @return A raw RGBC color reading
     */
    ColorMatching::RawRgbc getReading();

    /// How long the sensor collects the color sample, in milliseconds
    static constexpr uint8_t INTEGRATION_TIME_MS = TCS34725_INTEGRATIONTIME_50MS;

private:
    Adafruit_TCS34725 _colorSensor;
};


#endif //H2_ROVER_PROJECT_COLORSENSOR_H
