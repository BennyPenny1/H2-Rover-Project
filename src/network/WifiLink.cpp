#include "../../include/network/WifiLink.h"
#include "ArduinoLog.h"
#include "../../include/network/Network.h"

WifiLink::WifiLink(const char* ssid, const char* password)
    : _ssid(ssid), _password(password)
{
}

bool WifiLink::begin()
{
    if (WiFi.status() != WL_NO_MODULE)
    {
        return true;
    }

    Log.fatalln("Wifi Module not found.");
    return false;
}

bool WifiLink::tryConnect()
{
    return WiFi.begin(_ssid, _password) == WL_CONNECTED;
}

void WifiLink::disconnect()
{
    WiFi.disconnect();
}

bool WifiLink::isConnected()
{
    return WiFi.status() == WL_CONNECTED;
}
