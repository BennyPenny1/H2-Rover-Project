#include <Arduino.h>

#include "sensors/ColorSensor.h"
#include "motors/Motor.h"
#include "motors/MotorControl.h"
#include "Pins.h"
#include "sensors/TemperatureSensor.h"
#include "ArduinoLog.h"
#include "sensors/Button.h"
#include "Navigator.h"
#include "network/NetworkManager.h"
#include "sensors/TurbiditySensor.h"
#include "network/Network.h"

TemperatureSensor temperatureSensor(Pins::TEMPERATURE_SENSOR);
TurbiditySensor turbiditySensor(Pins::TURBIDITY_SENSOR);
ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorControl motorControl(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Button button(Pins::SECOND_PHASE_BUTTON);
Navigator navigator(motorControl, colorSensor);
NetworkManager networkManager(NetworkConfig{
    Network::SERVER_IP,
    Network::SERVER_PORT,
    Network::SSID,
    Network::PASSWORD,
});

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_INFO, &Serial);

    temperatureSensor.begin();
    if (!colorSensor.begin())
    {
        Log.errorln("Color Sensor initialization failed");
    }
    motorControl.begin();
    button.begin();

    networkManager.connect();
}

void loop()
{
    motorControl.arm();

    Log.infoln("Travelling first segment");
    navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);

    motorControl.forward(MotorPwm::STRAIGHT_PWM, MotorPwm::STRAIGHT_PWM);
    delay(MotorTiming::FIRST_CHECKPOINT_TURN_MS);

    Log.infoln("Turning");
    navigator.turnUntil(Color::Black, false);

    Log.infoln("Travelling second segment");
    navigator.travelLine(Color::Black, Color::Blue);

    Log.infoln("Travelling terrain segment");

    navigator.setDriveMode(DriveMode::Terrain);
    navigator.straightUntil(Color::White);

    Log.infoln("Finished Course");

    motorControl.stop();
    motorControl.disarm();

    Log.infoln("Waiting to start Phase 2");

    while (!button.isPressed())
    {
        delay(500);
    }
    Log.infoln("Beginning Phase 2");

    uint8_t sampleNumber = 1;

    while (true)
    {
        Log.infoln("Sample number: %d. Waiting to start.", sampleNumber);

        while (!button.isPressed())
        {
            delay(500);
        }
        Log.infoln("Taking sample");
        delay(3000);

        float temperature = temperatureSensor.readTemperature();
        float humidity = temperatureSensor.readHumidity();
        if (isnan(temperature) || isnan(humidity))
        {
            delay(2000);
            continue;
        }
        float turbidity = turbiditySensor.readAveragedTurbidity();

        networkManager.ensureConnected(Network::TEAM_ID_MSG);

        if (networkManager.sendData(Network::serializeMeasurements(temperature, humidity, turbidity)))
        {
            Log.infoln("Measurements successfully sent.");
            sampleNumber++;
        }
        else
        {
            Log.errorln("Measurements failed to send");
        }
    }
}
