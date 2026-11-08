#ifndef H2_ROVER_PROJECT_WIFICONNECTION_H
#define H2_ROVER_PROJECT_WIFICONNECTION_H

#include "WiFiS3.h"

class WifiConnection
{
public:
    WifiConnection(const char* ssid, const char* password);

    bool begin();
    bool isConnected();
    bool tryConnect();

private:
    const char* _ssid, _password;
    unsigned long _lastConnectionAttempt;
};


#endif //H2_ROVER_PROJECT_WIFICONNECTION_H
