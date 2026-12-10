#include "telemetry/ServerLink.h"
#include <ArduinoLog.h>
#include "telemetry/Telemetry.h"
#include "telemetry/WiFiConnection.h"


ServerLink::ServerLink(const ServerEndpoint& serverEndpoint)
    : _serverEndpoint(serverEndpoint)
{
}


bool ServerLink::connect(const String& handshakeMsg)
{
    if (!WiFiConnection::connect())
    {
        return false;
    }

    _remoteClient.stop();
    const auto ip = IPAddress(_serverEndpoint.ipBytes[0],
                             _serverEndpoint.ipBytes[1],
                             _serverEndpoint.ipBytes[2],
                             _serverEndpoint.ipBytes[3]);

    Log.infoln("Connecting to server: %s:%d", ip.toString().c_str(), _serverEndpoint.port);
    if (!_remoteClient.connect(ip, _serverEndpoint.port))
    {
        Log.warningln("Unable to connect to server.");
        return false;
    }

    Log.infoln("Connection to server established");

    if (!handshakeMsg.isEmpty() && !sendData(handshakeMsg))
    {
        Log.warningln("Handshake failed, closing socket");
        _remoteClient.stop();
        return false;
    }

    return true;
}

void ServerLink::disconnect()
{
    _remoteClient.stop();
    WiFiConnection::disconnect();
}

bool ServerLink::isConnected()
{
    return _remoteClient.connected();
}

bool ServerLink::sendData(const String& data)
{
    if (!isConnected())
    {
        return false;
    }

    const size_t written = _remoteClient.println(data);
    _remoteClient.flush();
    const bool success = written >= data.length();

    if (success)
    {
        Log.infoln("Message was successfully sent");
    }
    else
    {
        Log.errorln("Message was not sent");
    }

    return success;
}

void ServerLink::ensureConnected(const String& handshakeMsg)
{
    if (isConnected())
    {
        return;
    }

    while (!connect(handshakeMsg))
    {
        delay(CONNECTION_RETRY_DELAY_MS);
    }
}
