#ifndef H2_ROVER_PROJECT_COLORSENSOR_H
#define H2_ROVER_PROJECT_COLORSENSOR_H

#include <Adafruit_TCS34725.h>
#include "Color.h"


class ColorSensor
{
public:
    ColorSensor();
    bool begin();

    Color readColor(bool terrain = false);
    RawRgbc readRawData();

private:
    bool _ensureInitialized();

    Adafruit_TCS34725 _colorSensor;
    bool _initialized = false;
};


#endif //H2_ROVER_PROJECT_COLORSENSOR_H
