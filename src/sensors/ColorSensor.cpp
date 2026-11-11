#include "../../include/sensors/ColorSensor.h"
#include <ArduinoLog.h>

ColorSensor::ColorSensor()
    : _colorSensor(
        TCS34725_INTEGRATIONTIME_50MS,
        TCS34725_GAIN_4X
    )
{
}

bool ColorSensor::begin()
{
    _initialized = _colorSensor.begin();
    return _initialized;
}

Color ColorSensor::readColor()
{
    RawRgbc rgbc = readRawData();

    if (rgbc.r == 0 && rgbc.g == 0 && rgbc.b == 0 && rgbc.c == 0)
    {
        return Color::Unknown;
    }

    Color color = NormalizedRgbcToColor(normalizeRawRgbc(rgbc));
    Log.verboseln("Color: %s", toString(color));
    return color;
}

RawRgbc ColorSensor::readRawData()
{
    if (!_ensureInitialized())
    {
        return RawRgbc{0, 0, 0, 0};
    }

    _colorSensor.setInterrupt(false);
    delay(60);
    uint16_t r, g, b, c;
    _colorSensor.getRawData(&r, &g, &b, &c);
    Log.verboseln("r: %u, g: %u, b: %u, c: %u", r, g, b, c);
    _colorSensor.setInterrupt(true);
    return RawRgbc{r, g, b, c};
}



bool ColorSensor::_ensureInitialized()
{
    if (_initialized)
    {
        return true;
    }

    Log.warningln("Attempted to read color sensor but it has not been successfully initialized");
    Log.warningln("Attempting to initialize...");
    _initialized = _colorSensor.begin();

    if (!_initialized)
    {
        Log.errorln("Color sensor initialization failed");
    }

    return _initialized;
}
