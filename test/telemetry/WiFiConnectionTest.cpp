#include <Arduino.h>
#include <ArduinoLog.h>

#include "telemetry/WiFiConnection.h"

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
}

void loop()
{
    while (true)
    {
        WiFiConnection::connect();
        delay(3000);
    }
}
