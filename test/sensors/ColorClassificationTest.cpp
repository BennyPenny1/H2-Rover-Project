#include <Arduino.h>

#include "ArduinoLog.h"
#include "../../include/sensors/ColorSensor.h"

ColorSensor colorSensor;

constexpr int READING_INTERVAL_MS = 300;

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_INFO, &Serial);

    if (!colorSensor.begin())
    {
        Log.errorln("Color Sensor initialization failed");
    }
}

void loop()
{
    Color color = ColorMatching::classify(ColorMatching::normalize(colorSensor.getReading()));
    Log.infoln("Color: %s", ColorMatching::toString(color));
    delay(READING_INTERVAL_MS);
}


