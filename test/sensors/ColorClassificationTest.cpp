#include <Arduino.h>

#include "ArduinoLog.h"
#include "../../include/sensors/ColorSensor.h"

ColorSensor colorSensor;

constexpr int READING_INTERVAL_MS = 300;

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    if (!colorSensor.begin())
    {
        Log.errorln("Color Sensor initialization failed");
    }
}

void loop()
{
    colorSensor.readColor(true);
    delay(READING_INTERVAL_MS);
}
