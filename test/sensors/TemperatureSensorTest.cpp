#include <Arduino.h>

#include "ArduinoLog.h"
#include "Pins.h"
#include "../../include/sensors/TemperatureSensor.h"

TemperatureSensor temperatureSensor(Pins::TEMPERATURE_SENSOR);
float humidity, temperature;

void setup() {
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    temperatureSensor.begin();
}

void loop() {
    humidity = temperatureSensor.getHumidityReading();
    temperature = temperatureSensor.getTemperatureReading();
    delay(3000);
    Log.traceln("-----------------------");
}