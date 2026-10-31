#include <Arduino.h>

#include "ColorSensor.h"
#include "Motor.h"
#include "MotorControl.h"
#include "Pins.h"
#include "TempSensor.h"
#include "ArduinoLog.h"
#include "Navigator.h"

TempSensor tempSensor(Pins::TEMP_SENSOR);
ColorSensor colorSensor;
Motor rightMotor(Pins::RIGHT_MOTOR_INPUT1, Pins::RIGHT_MOTOR_INPUT2, Pins::RIGHT_MOTOR_PWM);
Motor leftMotor(Pins::LEFT_MOTOR_INPUT1, Pins::LEFT_MOTOR_INPUT2, Pins::LEFT_MOTOR_PWM);
MotorControl motorControl(rightMotor, leftMotor, Pins::MOTOR_STANDBY);
Navigator navigator(motorControl, colorSensor);

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_WARNING, &Serial);

    tempSensor.begin();
    colorSensor.begin();
    motorControl.begin();
    motorControl.arm();
}

void loop()
{
    delay(5000);
    float humidity = tempSensor.readHumidity();
    float temperature = tempSensor.readTemperature();
    delay(5000);

    Log.info("Humidity: %f\nTemperature: %f", humidity, temperature);

    Log.info("Travelling first segment");
    navigator.travelLine(Color::Purple, Color::Blue, Color::Green, Color::Yellow);

    Log.info("Turning");
    navigator.turnUntil(Color::Black);

    Log.info("Travelling second segment");
    navigator.travelLine(Color::Black, Color::Blue);

    Log.info("Travelling terrain segment");
    navigator.setDriveMode(DriveMode::Terrain);
    navigator.travelLine(Color::Purple, Color::Blue, Color::Green, Color::Yellow);

    Log.info("Finished Course");

    motorControl.stop();
    motorControl.disarm();

    while (true)
    {
        delay(5000);
    }
}
