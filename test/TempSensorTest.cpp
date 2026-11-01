#include <Arduino.h>

#include "ArduinoLog.h"
#include "Pins.h"
#include "TempSensor.h"

TempSensor tempSensor(Pins::TEMP_SENSOR);
float humidity, temperature;

void setup() {
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    tempSensor.begin();
}

void loop() {
    humidity = tempSensor.readHumidity();
    temperature = tempSensor.readTemperature();
    delay(5000);
}