#include "../include/TemperatureSensor.h"

#include "ArduinoLog.h"

TemperatureSensor::TemperatureSensor(uint8_t pin)
    : _tempSensor(pin, DHT11)
{
}

void TemperatureSensor::begin()
{
    _tempSensor.begin();
}

float TemperatureSensor::readHumidity()
{
    float humidity = _tempSensor.readHumidity();
    Log.traceln("Humidity: %f", humidity);
    return humidity;
}

float TemperatureSensor::readTemperature()
{
    float temperature = _tempSensor.readTemperature();
    Log.traceln("Temperature: %f", temperature);
    return temperature;
}
