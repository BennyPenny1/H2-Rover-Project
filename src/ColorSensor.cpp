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
    if (!_initialized)
    {
        Log.warningln("Attempted to read color sensor but it has not been successfully initialized");
        Log.warningln("Attempting to initialize...");
        _initialized = _colorSensor.begin();

        if (!_initialized)
        {
            Log.errorln("Color sensor initialization failed");
            return Color::Unknown;
        }
    }
    _colorSensor.setInterrupt(false);
    delay(60);
    float r, g, b;
    _colorSensor.getRGB(&r, &g, &b);
    Log.verbose("r: %F, g: %F, b: %F | ", r, g, b);
    _colorSensor.setInterrupt(true);
    Color color = RGBtoColor(r, g, b);
    Log.traceln("Color: %s",  toString(color));
    return color;
}

Color ColorSensor::RGBtoColor(float r, float g, float b)
{
    if ((r >= 100 && r <= 120) && (g >= 80 && g <= 100) && (b >= 65 && b <= 80)) return Color::Black;
    if ((r >= 90 && r <= 100) && (g >= 90 && g <= 100) && (b >= 60 && b <= 70)) return Color::White;
    if ((r >= 130 && r <= 150) && (g >= 60 && g <= 87) && (b >= 55 && b <= 75)) return Color::Purple;
    if ((r >= 140 && r <= 155) && (g >= 65 && g <= 85) && (b >= 40 && b <= 60)) return Color::Red;
    if ((r >= 105 && r <= 125) && (g >= 90 && g <= 110) && (b >= 35 && b <= 65)) return Color::Green;
    if ((r >= 70 && r <= 110) && (g >= 70 && g <= 110) && (b >= 80 && b <= 120)) return Color::Blue;
    if ((r >= 140 && r <= 165) && (g >= 70 && g <= 80) && (b >= 20 && b <= 50)) return Color::Yellow;
    if ((r >= 120 && r <= 150) && (g >= 8 && g <= 40) && (b >= 70 && b <= 110)) return Color::Pink;

    return Color::Unknown;
}
