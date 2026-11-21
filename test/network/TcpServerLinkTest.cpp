#include <Arduino.h>

#include "ArduinoLog.h"
#include "Navigator.h"
#include "network/Server.h"
#include "network/ServerLink.h"

ServerLink networkManager(ConnectionConfig{
    Server::SERVER_IP,
    Server::SERVER_PORT,
    Server::SSID,
    Server::PASSWORD,
});

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
    networkManager.connect();
}

void loop()
{
    while (true)
    {
        networkManager.ensureConnected(Server::TEAM_ID_MSG);
        networkManager.sendData(String("This is a Test :) "+ Server::TEAM_ID_MSG));

        delay(Server::MESSAGE_INTERVAL_MS);
    }
}
