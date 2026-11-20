#include <Arduino.h>

#include "ArduinoLog.h"
#include "Navigator.h"
#include "network/Network.h"
#include "network/NetworkManager.h"

NetworkManager networkManager(NetworkConfig{
    Network::SERVER_IP,
    Network::SERVER_PORT,
    Network::SSID,
    Network::PASSWORD,
});

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
    networkManager.connect();
}

void loop()
{
    Log.infoln("Reached destination");
    while (true)
    {
        networkManager.ensureConnected(Network::TEAM_ID_MSG);
        networkManager.sendData(String("This is a Test :) "+ Network::TEAM_ID_MSG));

        delay(3000);
    }

}
