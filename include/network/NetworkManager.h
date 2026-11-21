#ifndef H2_ROVER_PROJECT_NETWORKMANAGER_H
#define H2_ROVER_PROJECT_NETWORKMANAGER_H
#include <WiFiS3.h>

struct NetworkConfig
{
    IPAddress serverIP;
    uint16_t serverPort;
    const char* ssid;
    const char* password;
};

class NetworkManager
{
public:
    explicit NetworkManager(const NetworkConfig& networkConfig);

    bool connect(const String& handshakeMsg = "");
    void disconnect();
    bool isConnected();
    void ensureConnected(const String& handshakeMsg = "");

    bool sendData(const String& data);

private:
    bool connectWiFi();

    NetworkConfig _networkConfig;
    WiFiClient _wifiClient;
};

#endif //H2_ROVER_PROJECT_NETWORKMANAGER_H
