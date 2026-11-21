#ifndef H2_ROVER_PROJECT_NETWORK_H
#define H2_ROVER_PROJECT_NETWORK_H

#include <api/IPAddress.h>

namespace Network
{
    constexpr const char* SSID = "TP-Link_85B4";
    constexpr const char* PASSWORD = "83528804";

    const IPAddress SERVER_IP = IPAddress(192, 168, 0, 207);
    constexpr uint16_t SERVER_PORT = 5000;

    const String TEAM_ID_MSG = String(R"({"team_id": "tues_8_team_1"})");

    constexpr uint32_t CONNECTION_RETRY_MS = 5000;
    constexpr uint32_t WIFI_TIMEOUT_MS = 15000;
    constexpr uint32_t WIFI_POLL_MS = 250;

    inline String serializeMeasurements(float temperature, float humidity, float turbidity)
    {
        String dataJson = "{";
        dataJson += "\"temperature\": ";
        dataJson += temperature;
        dataJson += ", \"humidity\": ";
        dataJson += humidity;
        dataJson += ", \"turbidity\": ";
        dataJson += turbidity;
        dataJson += "}";
        return dataJson;
    }
}

#endif //H2_ROVER_PROJECT_NETWORK_H
