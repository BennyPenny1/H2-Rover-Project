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
#include "network/ServerLink.h"
#include "network/Telemetry.h"
#include "PathPlan.h"

TemperatureSensor temperatureSensor(Pins::TEMPERATURE_SENSOR);
TurbiditySensor turbiditySensor(Pins::TURBIDITY_SENSOR);
ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorCoordinator motorCoordinator(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Button button(Pins::SECOND_PHASE_BUTTON);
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
    for (const PathPlan::Plan plan : PathPlan::Plans)
    {
        Log.infoln("Press button to begin attempt. Path: %s, skipping data transmission: %t",
                   PathPlan::toString(plan.difficulty), plan.skipDataTransmission);

        while (button.getState() == ButtonState::None)
        {
            delay(Button::POLL_MS);
        }

        navigator.setTerrainMode(false);
        motorCoordinator.arm();

        Log.infoln("Travelling first segment");
        navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);

        Log.infoln("Reached first checkpoint");

        switch (plan.difficulty)
        {
        case PathPlan::Difficulty::Easy:
            motorCoordinator.forward(MotorPwm::STRAIGHT, MotorPwm::STRAIGHT);
            delay(MotorTiming::FIRST_CHECKPOINT_STRAIGHT_MS);
            break;
        case PathPlan::Difficulty::Medium:
            navigator.turnUntil(Color::Pink, true);
            delay(MotorTiming::FIRST_CHECKPOINT_TURN_MS);
            break;
        case PathPlan::Difficulty::Hard:
            navigator.turnUntil(Color::Black, false);
            delay(MotorTiming::FIRST_CHECKPOINT_TURN_MS);
            break;
        }

        bool completedCourse = false;

        while (!completedCourse)
        {
            navigator.setTerrainMode(false);

            Log.infoln("Travelling second segment");
            switch (plan.difficulty)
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

            Log.infoln("Hold button to start data transmission phase, or tap to retry second segment");

            ButtonState state = ButtonState::None;

            while (state == ButtonState::None)
            {
                state = button.getState();
            }

            if (state == ButtonState::Held)
            {
                completedCourse = true;
            }

            if (!completedCourse)
            {
                Log.infoln("Retrying second segment");
            }
        }

        motorCoordinator.disarm();

        if (plan.skipDataTransmission)
        {
            Log.infoln("Skipping data transmission");
            continue;
        }

        while (true)
        {
            bool stopTakingSamples = false;
            uint32_t start = millis();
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
