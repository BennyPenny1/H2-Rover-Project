#include <Arduino.h>

#include "ArduinoLog.h"
#include "Navigator.h"
#include "telemetry/ServerLink.h"
#include "telemetry/Telemetry.h"

ServerLink serverLink(Telemetry::ENDPOINT);

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
    serverLink.connect();
}

void loop()
{
    while (true)
    {
        serverLink.ensureConnected();
        serverLink.sendData(String("This is a Test :)"));

        delay(Telemetry::MESSAGE_INTERVAL_MS);
    }
}
