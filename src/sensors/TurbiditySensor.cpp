#include "sensors/TurbiditySensor.h"
#include "ArduinoLog.h"

TurbiditySensor::TurbiditySensor(uint8_t pin)
    : _pin(pin)
{
}

float TurbiditySensor::getReading()
{
    const int reading = analogRead(_pin);

    // Convert ADC reading (0–1023) to voltage (0–5V)
    const double voltage = reading * (5.0 / 1023.0);
    // NTU calculation
    const float ntu = -1120.4 * sq(voltage) + 5742.3 * voltage - 4353.8;
    Log.verboseln("Reading: %d", reading);
    Log.verboseln("Voltage: %F", voltage);
    Log.verboseln("Ntu: %F", ntu);
    return ntu;
}
