#include "../../include/network/WiFiConnection.h"

#include <WiFi.h>
#include <Arduino.h>
#include <ArduinoLog.h>

#include "network/Telemetry.h"

bool WiFiConnection::connect()
{

    if (WiFi.status() == WL_NO_MODULE)
    {
        Log.fatalln("WiFi module not found! Check board.");
        return false;
    }
    if (WiFi.status() == WL_CONNECTED)
    {
        Log.infoln("WiFi already connected");
        return true;
    }

    Log.traceln("Connecting to SSID: %s", WiFiConnection::SSID);

    WiFi.begin(WiFiConnection::SSID, WiFiConnection::PASSWORD);
    unsigned long start = millis();

    while (millis() - start < WIFI_TIMEOUT_MS)
    {
        delay(WIFI_POLL_MS);

        if (WiFi.status() == WL_CONNECTED)
        {
            Log.infoln("WiFi connected!");
            return true;
        }

        Log.warningln("Not connected to WiFi yet, Retrying");
    }

    Log.errorln("Wifi timed out.");
    return false;
}

void WiFiConnection::disconnect()
{
    WiFi.disconnect();
}
