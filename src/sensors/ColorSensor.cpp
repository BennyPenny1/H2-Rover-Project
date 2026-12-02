#include "../../include/sensors/ColorSensor.h"
#include <ArduinoLog.h>

ColorSensor::ColorSensor()
    : _colorSensor(
        INTEGRATION_TIME_MS,
        TCS34725_GAIN_4X
    )
{
}

bool ColorSensor::begin()
{
    return _colorSensor.begin();
}

ColorMatching::RawRgbc ColorSensor::getReading()
{
    uint16_t r, g, b, c;
    _colorSensor.getRawData(&r, &g, &b, &c);
    Log.verboseln("Raw Values: r: %u, g: %u, b: %u, c: %u", r, g, b, c);
    return ColorMatching::RawRgbc{r, g, b, c};
}




