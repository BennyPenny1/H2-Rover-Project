#ifndef H2_ROVER_PROJECT_NETWORKMANAGER_H
#define H2_ROVER_PROJECT_NETWORKMANAGER_H
#include <WiFiS3.h>

/**
 * A connection to the server
 */
class TcpServerLink
{
public:
    TcpServerLink();

    /**
     * @brief Attempts to establish a connection with the server
     *
     * @param handshakeMsg Message sent if a connection is established
     *
     * @return Whether or not the arduino was able to connect to the server
     */
    bool connect(const String& handshakeMsg = "");

    /**
     * @brief Disconnects from the server
     */
    void disconnect();

    /**
     * @returns Whether or not the server is connected
     */
    bool isConnected();

    /**
     * @brief lazily connects the the server and retries on failure
     */
    void ensureConnected(const String& handshakeMsg = "");

    /**
     * @param data Message to be sent to the server
     *
     * @return Whether or not the messages was successfully sent
     */
    bool sendData(const String& data);

private:
    bool _connectWiFi();

    static constexpr uint32_t CONNECTION_RETRY_MS = 5000;
    static constexpr uint32_t WIFI_TIMEOUT_MS = 15000;
    static constexpr uint32_t WIFI_POLL_MS = 250;

    WiFiClient _wifiClient;
};

#endif //H2_ROVER_PROJECT_NETWORKMANAGER_H
