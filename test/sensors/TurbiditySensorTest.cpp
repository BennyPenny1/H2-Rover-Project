#include <Arduino.h>

#include "ArduinoLog.h"
#include "Pins.h"
#include "sensors/TurbiditySensor.h"

TurbiditySensor turbiditySensor(Pins::TURBIDITY_SENSOR);
float humidity, temperature;

void setup() {
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
}

void loop() {
    turbiditySensor.readAveragedTurbidity();
    delay(500);
}
