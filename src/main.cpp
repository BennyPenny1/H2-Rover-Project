#include <Arduino.h>

#include "sensors/ColorSensor.h"
#include "motors/Motor.h"
#include "motors/MotorCoordinator.h"
#include "Pins.h"
#include "sensors/TemperatureSensor.h"
#include "ArduinoLog.h"
#include "sensors/Button.h"
#include "Navigator.h"
#include "sensors/TurbiditySensor.h"
#include "network/TcpServer.h"
#include "network/TcpServerLink.h"

TemperatureSensor temperatureSensor(Pins::TEMPERATURE_SENSOR);
TurbiditySensor turbiditySensor(Pins::TURBIDITY_SENSOR);
ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorCoordinator motorControl(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Button button(Pins::SECOND_PHASE_BUTTON);
Navigator navigator(motorControl, colorSensor);
TcpServerLink tcpServerLink;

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

    tcpServerLink.connect();
}

void loop()
{
    motorControl.arm();

    Log.infoln("Travelling first segment");
    navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);

    motorControl.forward(MotorPwm::STRAIGHT, MotorPwm::STRAIGHT);
    delay(MotorTiming::FIRST_CHECKPOINT_TURN_MS);

    Log.infoln("Turning");
    navigator.turnUntil(Color::Black, false);

    Log.infoln("Travelling second segment");
    navigator.travelLine(Color::Black, Color::Blue);

    Log.infoln("Travelling terrain segment");

    navigator.setTerrainMode(true);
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
        delay(TcpServer::MESSAGE_INTERVAL_MS);

        float temperature = temperatureSensor.getTemperatureReading();
        float humidity = temperatureSensor.getHumidityReading();
        float turbidity = turbiditySensor.getReading();

        tcpServerLink.ensureConnected(TcpServer::TEAM_ID_MSG);

        if (tcpServerLink.sendData(TcpServer::serializeMeasurements(temperature, humidity, turbidity)))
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
