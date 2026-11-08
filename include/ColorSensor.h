#ifndef H2_ROVER_PROJECT_COLORSENSOR_H
#define H2_ROVER_PROJECT_COLORSENSOR_H

#include <cstdint>
#include <Adafruit_TCS34725.h>

enum class Color
{
    Black,
    White,
    Purple,
    Red,
    Green,
    Blue,
    Yellow,
    Pink,
    Unknown,
};

inline const char* toString(Color color)
{
    switch (color)
    {
    case Color::Black: return "BLACK";
    case Color::White: return "WHITE";
    case Color::Purple: return "PURPLE";
    case Color::Red: return "RED";
    case Color::Green: return "GREEN";
    case Color::Blue: return "BLUE";
    case Color::Yellow: return "YELLOW";
    case Color::Pink: return "PINK";
    default: return "UNKNOWN";
    }
}

class ColorSensor
{
public:
    ColorSensor();
    bool begin();

    Color readColor();

private:
    Adafruit_TCS34725 _colorSensor;
    bool _initialized = false;

    static Color RGBtoColor(float r, float g, float b);
};


#endif //H2_ROVER_PROJECT_COLORSENSOR_H
