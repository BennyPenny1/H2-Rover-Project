#include <Arduino.h>

#include "ColorSensor.h"
#include "Motor.h"
#include "MotorControl.h"
#include "Pins.h"
#include "TemperatureSensor.h"
#include "ArduinoLog.h"
#include "Button.h"
#include "Navigator.h"
#include "TurbiditySensor.h"

TemperatureSensor temperatureSensor(Pins::TEMPERATURE_SENSOR);
TurbiditySensor turbiditySensor(Pins::TURBIDITY_SENSOR);
ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorControl motorControl(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Navigator navigator(motorControl, colorSensor);
Button button(Pins::SECOND_PHASE_BUTTON);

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
}

void loop()
{
    motorControl.arm();

    Log.infoln("Travelling first segment");
    navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);

    Log.infoln("Turning");
    navigator.turnUntil(Color::Black, false);

    Log.infoln("Travelling second segment");
    navigator.travelLine(Color::Black, Color::Blue);

    Log.infoln("Travelling terrain segment");
    navigator.setDriveMode(DriveMode::Terrain);
    navigator.travelLine(Color::Green, Color::Yellow, Color::Purple, Color::Blue);

    Log.infoln("Finished Course");

    motorControl.stop();
    motorControl.disarm();

    Log.info("Waiting to start Phase 2");
    while (!button.isPressed())
    {
        delay(500);
    }
    Log.info("Beginning Phase 2");

    delay(5000);
    float humidity = temperatureSensor.readHumidity();
    float temperature = temperatureSensor.readTemperature();
    delay(5000);
}
