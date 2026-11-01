#include "../include/TempSensor.h"

#include "ArduinoLog.h"

TempSensor::TempSensor(uint8_t pin)
    : _tempSensor(pin, DHT11)
{
}

void TempSensor::begin()
{
    _tempSensor.begin();
}

float TempSensor::readHumidity()
{
    float humidity = _tempSensor.readHumidity();
    Log.trace("Humidity: %f", humidity);
    return humidity;
}

float TempSensor::readTemperature()
{
    float temperature = _tempSensor.readTemperature();
    Log.trace("Temperature: %f", temperature);
    return temperature;
}
