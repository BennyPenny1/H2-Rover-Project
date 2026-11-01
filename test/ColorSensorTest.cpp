#include <Arduino.h>

#include "ArduinoLog.h"
#include "ColorSensor.h"

ColorSensor colorSensor;
Color color = Color::Unknown;

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    colorSensor.begin();
}

void loop()
{
    color = colorSensor.readColor();
    delay(5000);
}
