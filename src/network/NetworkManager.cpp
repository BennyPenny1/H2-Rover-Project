#include "network/NetworkManager.h"

NetworkManager::NetworkManager(WifiLink& wifiLink, TcpLink& tcpLink)
    : _wifiLink(wifiLink), _tcpLink(tcpLink)
{

}
