#ifndef H2_ROVER_PROJECT_NETWORKMANAGER_H
#define H2_ROVER_PROJECT_NETWORKMANAGER_H
#include "TcpLink.h"
#include "WifiLink.h"


class NetworkManager
{
public:
    NetworkManager(WifiLink& wifiLink, TcpLink& tcpLink);
    void begin();

    bool tryConnect();
    void disconnect();
    bool isConnected();

    bool sendData(const  char* data);

private:
    WifiLink& _wifiLink;
    TcpLink& _tcpLink;
};


#endif //H2_ROVER_PROJECT_NETWORKMANAGER_H
