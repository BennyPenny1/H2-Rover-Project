#include <Arduino.h>

#include "ArduinoLog.h"
#include "ColorSensor.h"

ColorSensor colorSensor;
Color color = Color::Unknown;

constexpr int NUM_READINGS = 20;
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
    RGB average = {0, 0, 0};

    Log.noticeln("Place color under sensor.");
    Log.noticeln("Starting in:");

    for (int i = 5; i > 0; i--)
    {
        Log.noticeln("%d", i);
        delay(1000);
    }

    for (int i = 0; i < NUM_READINGS; i++)
    {
        RGB reading = colorSensor.readRGB();

        average.r += reading.r;
        average.g += reading.g;
        average.b += reading.b;

        delay(READING_INTERVAL_MS);
    }

    average.r /= NUM_READINGS;
    average.g /= NUM_READINGS;
    average.b /= NUM_READINGS;

    Log.infoln("Averages out of %d readings:", NUM_READINGS);

    Log.infoln("R: %F", average.r);
    Log.infoln("G: %F", average.g);
    Log.infoln("B: %F", average.b);
}
