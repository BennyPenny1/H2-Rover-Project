#include <Arduino.h>

#include "MotorControl.h"
#include "Pins.h"

void leftMotorForward()
{
    digitalWrite(Pins::LEFT_MOTOR_INPUT1, HIGH);
    digitalWrite(Pins::LEFT_MOTOR_INPUT2, LOW);
    analogWrite(Pins::LEFT_MOTOR_PWM, MotorPwm::STRAIGHT_PWM);
}

void leftMotorBackward()
{
    digitalWrite(Pins::LEFT_MOTOR_INPUT1, LOW);
    digitalWrite(Pins::LEFT_MOTOR_INPUT2, HIGH);
    analogWrite(Pins::LEFT_MOTOR_PWM, MotorPwm::STRAIGHT_PWM);
}

void leftMotorStop()
{
    digitalWrite(Pins::LEFT_MOTOR_INPUT1, LOW);
    digitalWrite(Pins::LEFT_MOTOR_INPUT2, LOW);
    analogWrite(Pins::LEFT_MOTOR_PWM, 0);
}


void rightMotorForward()
{
    digitalWrite(Pins::RIGHT_MOTOR_INPUT1, HIGH);
    digitalWrite(Pins::RIGHT_MOTOR_INPUT2, LOW);
    analogWrite(Pins::RIGHT_MOTOR_PWM, MotorPwm::STRAIGHT_PWM);
}

void rightMotorBackward()
{
    digitalWrite(Pins::RIGHT_MOTOR_INPUT1, LOW);
    digitalWrite(Pins::RIGHT_MOTOR_INPUT2, HIGH);
    analogWrite(Pins::RIGHT_MOTOR_PWM, MotorPwm::STRAIGHT_PWM);
}

void rightMotorStop()
{
    digitalWrite(Pins::RIGHT_MOTOR_INPUT1, LOW);
    digitalWrite(Pins::RIGHT_MOTOR_INPUT2, LOW);
    analogWrite(Pins::RIGHT_MOTOR_PWM, 0);
}


void motorsBrake()
{
    rightMotorStop();
    leftMotorStop();
}


void motorsForward()
{
    rightMotorForward();
    leftMotorForward();
}

void motorsBackward()
{
    leftMotorBackward();
    rightMotorBackward();
}

void pivotLeft()
{
    leftMotorBackward();
    rightMotorForward();
}

void pivotRight()
{
    leftMotorForward();
    rightMotorBackward();
}


// ---------------- SETUP ----------------
void setup()
{
    Serial.begin(9600);
    pinMode(Pins::RIGHT_MOTOR_PWM, OUTPUT);
    pinMode(Pins::RIGHT_MOTOR_INPUT1, OUTPUT);
    pinMode(Pins::RIGHT_MOTOR_INPUT2, OUTPUT);
    pinMode(Pins::LEFT_MOTOR_PWM, OUTPUT);
    pinMode(Pins::LEFT_MOTOR_INPUT1, OUTPUT);
    pinMode(Pins::LEFT_MOTOR_INPUT2, OUTPUT);
    pinMode(Pins::MOTOR_STANDBY, OUTPUT);
    digitalWrite(Pins::MOTOR_STANDBY, HIGH);
    motorsBrake();


    Serial.println("=== MOTOR FUNCTION TEST ===");
    Serial.println("Sequence: Forward -> Backward -> Pivot Left -> Pivot Right -> Brake");
    delay(2000);
}


// ---------------- LOOP ----------------
void loop()
{
    Serial.println("FORWARD...");
    motorsForward();
    delay(2000);


    Serial.println("BACKWARD...");
    motorsBackward();
    delay(2000);


    Serial.println("PIVOT LEFT...");
    pivotLeft();
    delay(2000);


    Serial.println("PIVOT RIGHT...");
    pivotRight();
    delay(2000);


    Serial.println("BRAKE...");
    motorsBrake();
    delay(2000);


    Serial.println("Cycle complete — repeating...");
    delay(3000);
}
