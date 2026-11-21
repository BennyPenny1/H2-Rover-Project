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
    _begun = _colorSensor.begin();
    return _begun;
}

RawRgbc ColorSensor::getReading()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return RawRgbc{0, 0, 0, 0};
    }

    uint16_t r, g, b, c;
    _colorSensor.getRawData(&r, &g, &b, &c);
    Log.verboseln("Raw Values: r: %u, g: %u, b: %u, c: %u", r, g, b, c);
    return RawRgbc{r, g, b, c};
}


