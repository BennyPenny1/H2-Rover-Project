#ifndef H2_ROVER_PROJECT_NETWORKMANAGER_H
#define H2_ROVER_PROJECT_NETWORKMANAGER_H
#include <WiFiS3.h>

#include "Telemetry.h"

/**
 * A connection to the server
 */
class ServerLink
{
public:
    ServerLink(const ServerEndpoint& serverEndpoint);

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
    static constexpr uint32_t CONNECTION_RETRY_DELAY_MS = 5000;

    WiFiClient _remoteClient;
    const ServerEndpoint& _serverEndpoint;
};

#endif //H2_ROVER_PROJECT_NETWORKMANAGER_H
