#include "../include/ColorSensor.h"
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
    RGB rgb = readRGB();

    if (rgb.r == -1 && rgb.g == -1 && rgb.b == -1)
    {
        return Color::Unknown;
    }

    Color color = RGBtoColor(rgb);
    Log.verboseln("Color: %s",  toString(color));
    return color;
}

RGB ColorSensor::readRGB()
{
    if (!_ensureInitialized())
    {
        return RGB{-1, -1, -1 };
    }

    _colorSensor.setInterrupt(false);
    delay(60);
    float r, g, b;
    _colorSensor.getRGB(&r, &g, &b);
    Log.verboseln("r: %F, g: %F, b: %F | ", r, g, b);
    _colorSensor.setInterrupt(true);
    return RGB{r, g, b};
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