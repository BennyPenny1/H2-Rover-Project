#include "../../include/sensors/TemperatureSensor.h"

#include "ArduinoLog.h"

TemperatureSensor::TemperatureSensor(pin_size_t pin)
    : _tempSensor(pin, DHT11)
{
}

void TemperatureSensor::begin()
{
    if (_begun)
    {
        return;
    }

    bool _begun = true;
    _tempSensor.begin();
}

float TemperatureSensor::getHumidityReading()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return -1;
    }

    float humidity = _tempSensor.readHumidity();
    Log.traceln("Humidity: %F", humidity);
    return humidity;
}

float TemperatureSensor::getTemperatureReading()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return -1;
    }

    float temperature = _tempSensor.readTemperature();
    Log.traceln("Temperature: %F", temperature);
    return temperature;
}
