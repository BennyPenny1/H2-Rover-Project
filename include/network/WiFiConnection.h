#ifndef H2_ROVER_PROJECT_WIFICONNECTION_H
#define H2_ROVER_PROJECT_WIFICONNECTION_H
#include <cstdint>

/**
 * @brief Static class responsible for the arduino's connection to the competition's wifi
 */
class WiFiConnection
{
public:
    /**
     * @return True if WiFi is already connected or successfully connects
     */
    static bool connect();

    /**
     * @brief disconnects the arduino from WiFi
     */
    static void disconnect();

private:
    // WiFi credentials
    static constexpr const char* SSID = "TP-Link_85B4";
    static constexpr const char* PASSWORD = "83528804";

    /// Time that the WiFi retries connection until determining it failed
    static constexpr uint32_t WIFI_TIMEOUT_MS = 30000;
    /// Time between checking whether the WiFi has connected
    static constexpr uint32_t WIFI_POLL_MS = 500;
};


#endif //H2_ROVER_PROJECT_WIFICONNECTION_H
