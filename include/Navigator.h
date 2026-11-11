#ifndef H2_ROVER_PROJECT_LINEFOLLOWER_H
#define H2_ROVER_PROJECT_LINEFOLLOWER_H

#include "sensors/ColorSensor.h"
#include "motors/MotorControl.h"

enum class DriveMode
{
    Normal,
    Terrain
};

class Navigator
{
public:
    Navigator(MotorControl& motorControl, ColorSensor& colorSensor);

    void setDriveMode(DriveMode driveMode);
    DriveMode driveMode();

    void travelLine(Color straight, Color destination);
    void travelLine(Color right, Color left, Color destination);
    void travelLine(Color right, Color left, Color straight, Color destination);

    void turnUntil(Color destination, bool turnRight);

private:
    void _arc(bool turnRight);
    void _pivot(bool turnRight);
    void _straight();
    Color _readColor();

    MotorControl& _motorControl;
    ColorSensor& _colorSensor;

    DriveMode _driveMode = DriveMode::Normal;
};


#endif //H2_ROVER_PROJECT_LINEFOLLOWER_H
