#include "../../include/sensors/TemperatureSensor.h"

#include "ArduinoLog.h"

TemperatureSensor::TemperatureSensor(pin_size_t pin)
    : _tempSensor(pin, DHT11)
{
}

void TemperatureSensor::begin()
{
    _tempSensor.begin();
}

float TemperatureSensor::getHumidityReading()
{
    const float humidity = _tempSensor.readHumidity();
    Log.traceln("Humidity: %F", humidity);
    return humidity;
}

float TemperatureSensor::getTemperatureReading()
{
    const float temperature = _tempSensor.readTemperature();
    Log.traceln("Temperature: %F", temperature);
    return temperature;
}
