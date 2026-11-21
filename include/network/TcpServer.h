#ifndef H2_ROVER_PROJECT_NETWORK_H
#define H2_ROVER_PROJECT_NETWORK_H

#include <api/IPAddress.h>

/**
 * @brief Constants responsible for the transmission of data
 */
namespace TcpServer
{
    constexpr const char* SSID = "TP-Link_85B4";
    constexpr const char* PASSWORD = "83528804";

    const IPAddress IP = IPAddress(192, 168, 0, 248);
    constexpr uint16_t PORT = 5000;

    const String TEAM_ID_MSG = String(R"({"team_id": "tues_8_team_1"})");

    constexpr uint32_t MESSAGE_INTERVAL_MS = 3000;


    /**
     * @return Measurements serialized in the format that the server expects
     */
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
