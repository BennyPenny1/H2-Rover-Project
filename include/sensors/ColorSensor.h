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

    /// Register setting for how long the sensor collects each color sample
    static constexpr uint8_t INTEGRATION_TIME = TCS34725_INTEGRATIONTIME_50MS;

    /// How long the sensor collects the color sample, in milliseconds (must match INTEGRATION_TIME)
    static constexpr uint16_t INTEGRATION_TIME_MS = 50;

private:
    Adafruit_TCS34725 _colorSensor;
};


#endif //H2_ROVER_PROJECT_COLORSENSOR_H
