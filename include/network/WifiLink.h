#ifndef H2_ROVER_PROJECT_WIFICONNECTION_H
#define H2_ROVER_PROJECT_WIFICONNECTION_H

#include "WiFiS3.h"

class WifiLink
{
public:
    WifiLink(const char* ssid, const char* password);
    bool begin();

    bool tryConnect();
    void disconnect();
    bool isConnected();


private:
    const char* _ssid;
    const char* _password;
    WiFiClient _wifiClient;
};


#endif //H2_ROVER_PROJECT_WIFICONNECTION_H
