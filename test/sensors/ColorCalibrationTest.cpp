#include <Arduino.h>

#include "ArduinoLog.h"
#include "sensors/ColorSensor.h"

ColorSensor colorSensor;

constexpr int NUM_READINGS = 20;
constexpr int READING_INTERVAL_MS = ColorSensor::INTEGRATION_TIME_MS;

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
    uint32_t sumR = 0;
    uint32_t sumG = 0;
    uint32_t sumB = 0;
    uint32_t sumC = 0;

    Log.noticeln("Place color under sensor.");
    Log.noticeln("Starting in:");

    for (int i = 5; i > 0; i--)
    {
        Log.noticeln("%d", i);
        delay(1000);
    }

    for (int i = 0; i < NUM_READINGS; i++)
    {
        ColorMatching::RawRgbc reading = colorSensor.getReading();

        sumR += reading.r;
        sumG += reading.g;
        sumB += reading.b;
        sumC += reading.c;

        delay(READING_INTERVAL_MS);
    }

    ColorMatching::RawRgbc average = {
        static_cast<uint16_t>(sumR / NUM_READINGS),
        static_cast<uint16_t>(sumG / NUM_READINGS),
        static_cast<uint16_t>(sumB / NUM_READINGS),
        static_cast<uint16_t>(sumC / NUM_READINGS)
    };

    Log.infoln("Raw Averages out of %d readings:", NUM_READINGS);
    Log.infoln("r: %u, g: %u, b: %u, c: %u", average.r, average.g, average.b, average.c);
    ColorMatching::NormalizedRgbc normalized = ColorMatching::normalize(average);
    Log.infoln("Normalized Averages out of %d readings:", NUM_READINGS);
    Log.infoln("r: %F, g: %F, b: %F", normalized.r, normalized.g, normalized.b);
}
