#include "../../include/sensors/TurbiditySensor.h"
#include "ArduinoLog.h"

TurbiditySensor::TurbiditySensor(uint8_t pin)
    : _pin(pin)
{
}

float TurbiditySensor::readTurbidity() const
{
    int reading = analogRead(_pin);

    // Convert ADC reading (0–1023) to voltage (0–5V)
    float voltage = reading * (5.0 / 1023.0);
    // NTU calculation
    float ntu = -1120.4 * sq(voltage) + 5742.3 * voltage - 4353.8;
    Log.verboseln("Reading: %d", reading);
    Log.verboseln("Voltage: %F", voltage);
    Log.verboseln("Ntu: %F", ntu);
    return ntu;
}

float TurbiditySensor::readAveragedTurbidity() const
{
    float readings[AVERAGE_READINGS_COUNT];

    for (uint8_t i = 0; i < AVERAGE_READINGS_COUNT; i++)
    {
        float reading = readTurbidity();

        // insertion sort
        uint8_t j = i;
        while (j > 0 && readings[j - 1] > reading)
        {
            readings[j] = readings[j - 1];
            j--;
        }
        readings[j] = reading;

        delay(AVERAGE_READING_INTERVAL_MS);
    }

    float sum = 0;
    for (uint8_t i = TRIM_COUNT; i < TRIM_COUNT + MIDDLE_READINGS_COUNT; i++)
    {
        sum += readings[i];
    }

    float average = sum / MIDDLE_READINGS_COUNT;
    Log.verboseln("Averaged Ntu: %F", average);
    return average;
}