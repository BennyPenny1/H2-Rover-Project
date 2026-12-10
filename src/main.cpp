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
#include "telemetry/ServerLink.h"
#include "telemetry/Telemetry.h"
#include "PathPlan.h"

TemperatureSensor temperatureSensor(Pins::TEMPERATURE_SENSOR);
TurbiditySensor turbiditySensor(Pins::TURBIDITY_SENSOR);
ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorCoordinator motorCoordinator(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Button button(Pins::BUTTON);
Navigator navigator(motorCoordinator, colorSensor);
ServerLink serverLink(Telemetry::ENDPOINT);


void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_INFO, &Serial);

    temperatureSensor.begin();
    if (!colorSensor.begin())
    {
        Log.errorln("Color Sensor initialization failed");
    }
    motorCoordinator.begin();
    button.begin();
}

void loop()
{
    for (const PathPlan::Difficulty difficulty : PathPlan::Plan)
    {
        Log.infoln("Press button to begin attempt. Path: %s", PathPlan::toString(difficulty));

        while (button.getState() == ButtonState::None)
        {
            delay(Button::POLL_MS);
        }

        navigator.setTerrainMode(false);
        motorCoordinator.arm();

        Log.infoln("Travelling first segment");
        navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);

        Log.infoln("Reached first checkpoint");
        motorCoordinator.drive(MotorPwm::STRAIGHT, MotorPwm::STRAIGHT, MotorTiming::FIRST_CHECKPOINT_STRAIGHT_MS);

        switch (difficulty)
        {
        case PathPlan::Difficulty::Easy:
            break;
        case PathPlan::Difficulty::Medium:
            navigator.turnUntil(Color::Pink, true);
            break;
        case PathPlan::Difficulty::Hard:
            motorCoordinator.drive(MotorPwm::STRAIGHT, MotorPwm::STRAIGHT, MotorTiming::FIRST_CHECKPOINT_STRAIGHT_MS);
            navigator.turnUntil(Color::Black, false);
            break;
        }

        bool skippingDataTransmission = false;

        while (true)
        {
            navigator.setTerrainMode(false);

            Log.infoln("Travelling second segment");
            switch (difficulty)
            {
            case PathPlan::Difficulty::Easy:
                navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);
                break;
            case PathPlan::Difficulty::Medium:
                navigator.travelLine(Color::Green, Color::Pink, Color::Blue);
                break;
            case PathPlan::Difficulty::Hard:
                navigator.travelLine(Color::Black, Color::Blue);
                break;
            }

            Log.infoln("Travelling terrain segment");
            navigator.setTerrainMode(true);
            navigator.straightUntil(Color::White);

            Log.infoln("Finished Course");

            motorCoordinator.stop();
            motorCoordinator.disarm();

            Log.infoln("\nTap to retry second segment\n"
                "Double tap to start data transmission phase\n"
                "Hold to skip data transmission phase and start your next run");

            const ButtonState state = button.waitForState();

            if (state == ButtonState::SingleTapped)
            {
                Log.infoln("Retrying second segment");
                motorCoordinator.arm();
                continue;
            }

            Log.infoln("Finished second segment");

            if (state == ButtonState::DoubleTapped)
            {
                Log.infoln("beginning data transmission");
                break;
            }

            if (state == ButtonState::Held)
            {
                Log.infoln("Skipping data transmission");
                skippingDataTransmission = true;
                break;
            }
        }

        if (skippingDataTransmission)
        {
            continue;
        }

        while (true)
        {
            bool stopTakingSamples = false;
            const uint32_t start = millis();
            while (millis() - start < Telemetry::MESSAGE_INTERVAL_MS)
            {
                if (button.getState() != ButtonState::None)
                {
                    stopTakingSamples = true;
                    break;
                }
                delay(Button::POLL_MS);
            }

            if (stopTakingSamples)
            {
                break;
            }

            Log.traceln("Taking sample");
            serverLink.ensureConnected(Telemetry::TEAM_ID_MSG);

            const float temperature = temperatureSensor.getTemperatureReading();
            const float humidity = temperatureSensor.getHumidityReading();
            const float turbidity = turbiditySensor.getReading();

            if (serverLink.sendData(Telemetry::serializeMeasurements(temperature, humidity, turbidity)))
            {
                Log.infoln("Measurements successfully sent.");
            }
            else
            {
                Log.errorln("Measurements failed to send");
            }
        }
    }

    Log.infoln("All path attempts finished!!");
    while (true)
    {
        delay(500);
    }
}
