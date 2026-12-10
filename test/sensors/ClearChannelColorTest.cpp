#include <Arduino.h>

#include "ArduinoLog.h"
#include "sensors/ColorSensor.h"

ColorSensor colorSensor;

constexpr int NUM_READINGS = 20;
constexpr int READING_INTERVAL_MS = ColorSensor::INTEGRATION_TIME_MS;

uint16_t getAverageClearReading()
{
    uint32_t sumClear = 0;

    Log.noticeln("Starting the reading in:");

    for (int i = 5; i > 0; i--)
    {
        Log.noticeln("%d", i);
        delay(1000);
    }

    for (int i = 0; i < NUM_READINGS; i++)
    {
        sumClear += colorSensor.getReading().c;
        delay(READING_INTERVAL_MS);
    }

    uint16_t averageClear = static_cast<uint16_t>(sumClear / NUM_READINGS);
    Log.infoln("%s average clear reading: %u", averageClear);
    return averageClear;
}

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
    Log.noticeln("Compare any two colors (black, brown, or white).");
    uint16_t firstAverage = getAverageClearReading();

    Log.noticeln("Now place a different color under the sensor.");
    uint16_t secondAverage = getAverageClearReading();

    uint16_t midpoint = static_cast<uint16_t>((static_cast<uint32_t>(firstAverage) + secondAverage) / 2);
    Log.infoln("Midpoint between average clear readings: %u", midpoint);
}