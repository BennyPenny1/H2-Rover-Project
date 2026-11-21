#include "network/TcpServerLink.h"
#include <ArduinoLog.h>
#include "network/TcpServer.h"


TcpServerLink::TcpServerLink()
{
}


bool TcpServerLink::connect(const String& handshakeMsg)
{
    if (!_connectWiFi())
    {
        return false;
    }

    _wifiClient.stop();
    if (!_wifiClient.connect(TcpServer::IP, TcpServer::PORT))
    {
        Log.warningln("TCP server did not connect");
        return false;
    }

    if (!handshakeMsg.isEmpty() && !sendData(handshakeMsg))
    {
        Log.warningln("Handshake failed, closing socket");
        _wifiClient.stop();
        return false;
    }

    return true;
}

void TcpServerLink::disconnect()
{
    _wifiClient.stop();
    WiFi.disconnect();
}

bool TcpServerLink::isConnected()
{
    return WiFi.status() == WL_CONNECTED && _wifiClient.connected();
}

bool TcpServerLink::sendData(const String& data)
{
    if (!_wifiClient.connected())
    {
        return false;
    }

    size_t written = _wifiClient.println(data);
    _wifiClient.flush();
    return written >= data.length();
}

void TcpServerLink::ensureConnected(const String& handshakeMsg)
{
    if (isConnected())
    {
        return;
    }

    while (!connect(handshakeMsg))
    {
        delay(CONNECTION_RETRY_MS);
    }
}

bool TcpServerLink::_connectWiFi()
{
    if (WiFi.status() == WL_NO_MODULE)
    {
        Log.fatalln("WiFi module not found! Check board.");
        return false;
    }
    if (WiFi.status() == WL_CONNECTED)
    {
        return true;
    }

    Log.traceln("Connecting to SSID: %s", TcpServer::SSID);

    WiFi.begin(TcpServer::SSID, TcpServer::PASSWORD);
    unsigned long start = millis();

    while (millis() - start < WIFI_TIMEOUT_MS)
    {
        delay(WIFI_POLL_MS);

        if (WiFi.status() == WL_CONNECTED)
        {
            Log.infoln("WiFi connected!");
            return true;
        }
    }

    Log.errorln("Wifi timed out.");
    return false;
}
