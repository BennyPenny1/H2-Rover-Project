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
    struct RecoveryState
    {
        bool isLost = false;
        bool sweepRight = false;
        uint8_t sweepLimit = defaultSweepLimit;
        uint8_t sweepStepsTaken = 0;
    };

    enum class TurnDirection
    {
        Straight,
        Right,
        Left
    };

    void _makeRecoveryAdjustment(RecoveryState& navigationContext);
    void _onLine(RecoveryState& recoveryState, TurnDirection turnDirection);

    void _pivot(bool turnRight);
    void _nudge(bool turnRight);
    void _straight(bool creep = false);
    Color _readColor();

    static constexpr uint8_t defaultSweepLimit = 4; // number of arc adjustments before declaring lost
    static constexpr float NUDGE_MULTIPLIER = .75;

    MotorControl& _motorControl;
    ColorSensor& _colorSensor;

    DriveMode _driveMode = DriveMode::Normal;
};


#endif //H2_ROVER_PROJECT_LINEFOLLOWER_H
