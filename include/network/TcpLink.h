#ifndef H2_ROVER_PROJECT_TCPSERVER_H
#define H2_ROVER_PROJECT_TCPSERVER_H

#include <WiFiClient.h>
#include <api/IPAddress.h>

class TcpLink
{
public:
    TcpLink(IPAddress& ip, uint16_t port);

    bool tryConnect();
    void disconnect();
    bool isConnected();

    bool sendData(const char* data);

private:
    IPAddress _ip;
    uint16_t _port;
    WiFiClient _client;
};


#endif //H2_ROVER_PROJECT_TCPSERVER_H
