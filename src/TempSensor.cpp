#include "../include/TempSensor.h"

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
    return _tempSensor.readHumidity();
}

float TempSensor::readTemperature()
{
    return _tempSensor.readTemperature();
}
