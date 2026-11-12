#include "network/NetworkManager.h"
#include <ArduinoLog.h>

#include "network/Network.h"

NetworkManager::NetworkManager(const NetworkConfig& networkConfig)
    : _networkConfig(networkConfig)
{
}


bool NetworkManager::connect(const String& handshakeMsg)
{
    if (WiFi.status() == WL_NO_MODULE)
    {
        Log.fatalln("No WiFi module found");
        return false;
    }

    if (WiFi.status() != WL_CONNECTED)
    {
        Log.infoln("Connecting to WiFi: %s", _networkConfig.ssid);
        if (WiFi.begin(_networkConfig.ssid, _networkConfig.password) != WL_CONNECTED)
        {
            Log.warningln("WiFi did not connect");
            return false;
        }
    }

    _wifiClient.stop();
    if (!_wifiClient.connect(_networkConfig.serverIP, _networkConfig.serverPort))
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

void NetworkManager::disconnect()
{
    _wifiClient.stop();
    WiFi.disconnect();
}

bool NetworkManager::isConnected()
{
    return WiFi.status() == WL_CONNECTED && _wifiClient.connected();
}

bool NetworkManager::sendData(const String& data)
{
    if (!_wifiClient.connected())
    {
        return false;
    }

    size_t written = _wifiClient.println(data);
    _wifiClient.flush();
    return written >= data.length();
}

void NetworkManager::ensureConnected(const String& handshakeMsg)
{
    if (isConnected())
    {
        return;
    }

    while (!connect(handshakeMsg))
    {
        delay(Network::CONNECTION_RETRY_MS);
    }
}