#ifndef H2_ROVER_PROJECT_LINEFOLLOWER_H
#define H2_ROVER_PROJECT_LINEFOLLOWER_H

#include "sensors/ColorSensor.h"
#include "motors/MotorControl.h"

enum class DriveMode
{
    Normal,
    Terrain
};


namespace MotorPwm
{
    constexpr uint8_t STRAIGHT_PWM = 105;
    constexpr uint8_t TURN_PWM = 155;

    constexpr float STRAIGHT_OBSTACLE_MULTIPLIER = 2;
    constexpr float TURN_OBSTACLE_MULTIPLIER = 1.1;
    constexpr float ARC_INNER_MULTIPLIER = 0.8 ;
    constexpr float NUDGE_MULTIPLIER = .65;
}

namespace MotorTiming
{
    constexpr uint16_t STRAIGHT_STEP_MS = 100; // going straight forward
    constexpr uint16_t ARC_STEP_MS = 100; // mostly forward with turn adjustment
    constexpr uint16_t NUDGE_STEP_MS = 100; // less aggressive than pivot
    constexpr uint16_t PIVOT_STEP_MS = 125; // turning in place
    constexpr uint16_t SETTLE_MS = 85; // time it takes for rover to stop rolling

    constexpr  uint16_t FIRST_CHECKPOINT_TURN_MS = 500;
    constexpr  uint16_t FIRST_CHECKPOINT_STRAIGHT_MS = 350;
}

static_assert(MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER <= 255,
              "Terrain straight PWM exceeds 255");
static_assert(MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER <= 255,
              "Terrain turn PWM exceeds 255");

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
    void straightUntil(Color destination);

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
    void _arc(bool turnRight);
    void _straight();
    Color _readColor();

    static constexpr uint8_t defaultSweepLimit = 4; // number of arc adjustments before declaring lost

    MotorControl& _motorControl;
    ColorSensor& _colorSensor;

    DriveMode _driveMode = DriveMode::Normal;
};


#endif //H2_ROVER_PROJECT_LINEFOLLOWER_H
