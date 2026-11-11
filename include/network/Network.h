#ifndef H2_ROVER_PROJECT_NETWORK_H
#define H2_ROVER_PROJECT_NETWORK_H

#include <api/IPAddress.h>

namespace NetworkConfig
{
    constexpr const char* SSID = "TP-Link_85B4";

    const IPAddress SERVER_IP = IPAddress(192, 168, 0, 86);
    constexpr const char* PASSWORD = "83528804";
    constexpr uint16_t SERVER_PORT = 5000;

    constexpr const char* TEAM_ID = "tues_8_team_1";

    constexpr uint32_t WIFI_RETRY_MS = 5000;
    constexpr uint32_t SEND_INTERVAL_MS = 2000;

    inline const char* serializeMeasurements(float temperature, float humidity, float turbidity)
    {

    }
}

#endif //H2_ROVER_PROJECT_NETWORK_H
