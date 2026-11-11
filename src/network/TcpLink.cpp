#include "network/TcpLink.h"

TcpLink::TcpLink(IPAddress& ip, uint16_t port)
    : _ip(ip), _port(port), _client()
{
}

bool TcpLink::tryConnect()
{
    return _client.connect(_ip, _port);
}

void TcpLink::disconnect()
{
    _client.stop();
}

bool TcpLink::isConnected()
{
    return _client.connected();
}

bool TcpLink::sendData(const char* data)
{
    if (!_client.connected())
    {
        return false;
    }

    _client.println(data);
    _client.flush();
    return true;
}


