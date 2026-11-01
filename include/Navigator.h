#ifndef H2_ROVER_PROJECT_LINEFOLLOWER_H
#define H2_ROVER_PROJECT_LINEFOLLOWER_H

#include "ColorSensor.h"
#include "MotorControl.h"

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

    void turnUntil(Color destination, bool turnRight = false);

private:
    void _arc(bool turnRight = false);
    void _pivot(bool turnRight = false);
    void _straight();
    Color _readColor();

    MotorControl& _motorControl;
    ColorSensor& _colorSensor;

    DriveMode _driveMode = DriveMode::Normal;
};


#endif //H2_ROVER_PROJECT_LINEFOLLOWER_H
