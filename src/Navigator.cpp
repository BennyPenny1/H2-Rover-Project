#include "Navigator.h"
#include "ArduinoLog.h"


Navigator::Navigator(MotorControl& motorControl, ColorSensor& colorSensor)
    : _motorControl(motorControl), _colorSensor(colorSensor)
{
}

void Navigator::travelLine(Color right, Color left, Color straight, Color destination)
{
    bool reachedDestination = false;

    RecoveryState recoveryState;

    Color currentColor = Color::Unknown;

    while (!reachedDestination)
    {
        Log.traceln("---------start of iteration-----------");
        currentColor = _readColor();

        if (currentColor == destination)
        {
            Log.traceln("Reached Destination");
            reachedDestination = true;
        }
        else if (currentColor == straight)
        {
            Log.traceln("Going straight");
            _straight();
            _onLine(recoveryState, TurnDirection::Straight);
        }
        else if (currentColor == right)
        {
            Log.traceln("Nudging left");
            _nudge(false);
            _onLine(recoveryState, TurnDirection::Left);
        }
        else if (currentColor == left)
        {
            Log.traceln("Nudging right");
            _nudge(true);
            _onLine(recoveryState, TurnDirection::Right);
        }
        else
        {
            Log.traceln("Making Recovery Adjustment");
            _makeRecoveryAdjustment(recoveryState);
        }

        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::travelLine(Color right, Color left, Color destination)
{
    bool reachedDestination = false;

    RecoveryState recoveryState;
    Color currentColor = Color::Unknown;

    while (!reachedDestination)
    {
        Log.traceln("---------start of iteration-----------");
        currentColor = _readColor();

        if (currentColor == destination)
        {
            Log.traceln("Reached Destination");
            reachedDestination = true;
        }
        else if (currentColor == right || currentColor == left)
        {
            const bool turnRight = currentColor == left;
            Log.traceln("Arcing %s", turnRight ? "right" : "left");
            _arc(turnRight);
            _onLine(recoveryState, turnRight ? TurnDirection::Right : TurnDirection::Left);
        }
        else
        {
            Log.traceln("Making recovery adjustment");
            _makeRecoveryAdjustment(recoveryState);
        }

        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::travelLine(Color straight, Color destination)
{
    bool reachedDestination = false;

    RecoveryState recoveryState;
    Color currentColor = Color::Unknown;

    while (!reachedDestination)
    {
        Log.traceln("---------start of iteration-----------");
        currentColor = _readColor();

        if (currentColor == destination)
        {
            Log.traceln("Reached Destination");
            reachedDestination = true;
        }
        else if (currentColor == straight)
        {
            Log.traceln("Going Straight");
            _straight();
            _onLine(recoveryState, TurnDirection::Straight);
        }
        else
        {
            Log.traceln("Making recovery adjustment");
            _makeRecoveryAdjustment(recoveryState);
        }


        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::turnUntil(Color destination, bool turnRight)
{
    bool reachedDestination = false;

    Color currentColor = Color::Unknown;

    while (!reachedDestination) // turn left incrementally until find desired line
    {
        Log.traceln("---------start of iteration-----------");

        currentColor = _readColor();

        if (currentColor == destination)
        {
            Log.traceln("Reached Destination");
            reachedDestination = true;
        }
        else // need to turn more
        {
            Log.traceln("Pivoting %s", turnRight ? "right" : "left");
            _pivot(turnRight);
        }
        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::straightUntil(Color destination)
{
    bool reachedDestination = false;

    Color currentColor = Color::Unknown;

    while (!reachedDestination) // turn left incrementally until find desired line
    {
        Log.traceln("---------start of iteration-----------");

        currentColor = _readColor();

        if (currentColor == destination)
        {
            Log.traceln("Reached Destination");
            reachedDestination = true;
        }
        else // need to go forward more
        {
            _straight();
            delay(MotorTiming::STRAIGHT_STEP_MS);
        }
        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::_onLine(RecoveryState& recoveryState, TurnDirection turnDirection)
{
    if (turnDirection != TurnDirection::Straight)
    {
        recoveryState.sweepRight = turnDirection == TurnDirection::Right; // color indicates which side we're on
    }
    //else if (recoveryState.sweepStepsTaken > 0) // assume we overcorrect
    //{
    //    recoveryState.sweepRight = !recoveryState.sweepRight;
    //}

    recoveryState.isLost = false;
    recoveryState.sweepLimit = defaultSweepLimit;
    recoveryState.sweepStepsTaken = 0;
}


void Navigator::_makeRecoveryAdjustment(RecoveryState& recoveryState)
{
    if (!recoveryState.isLost)
    {
        if (recoveryState.sweepStepsTaken < defaultSweepLimit)
        {
            Log.traceln("Nudging to %s", recoveryState.sweepRight ? "right" : "left");
            _nudge(recoveryState.sweepRight);
            recoveryState.sweepStepsTaken++;
            return;
        }
        // arc adjustments didnt work, switch to searching in place
        recoveryState.isLost = true;
        recoveryState.sweepRight = !recoveryState.sweepRight; // first sweep goes against the last correction
        recoveryState.sweepStepsTaken = 0;
        Log.traceln("Determined Rover is lost. Sweep Direction: %s", recoveryState.sweepRight ? "right" : "left");
    }
    else if (recoveryState.sweepStepsTaken >= recoveryState.sweepLimit)
    // sweep in current direction failed, go other way
    {
        recoveryState.sweepRight = !recoveryState.sweepRight;
        recoveryState.sweepLimit += defaultSweepLimit;
        recoveryState.sweepStepsTaken = 0;
        Log.traceln("Flipping sweep direction to %s, Sweep Steps: %d", recoveryState.sweepRight ? "right" : "left",
                    recoveryState.sweepLimit);
    }

    Log.traceln("Pivoting %s", recoveryState.sweepRight ? "right" : "left");
    _pivot(recoveryState.sweepRight);
    recoveryState.sweepStepsTaken++;
}

void Navigator::setDriveMode(DriveMode driveMode)
{
    _driveMode = driveMode;
}

DriveMode Navigator::driveMode()
{
    return _driveMode;
}


void Navigator::_nudge(bool turnRight)
{
    uint8_t pwm;

    switch (_driveMode)
    {
    case DriveMode::Terrain:
        pwm = MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER;
        break;
    default:
        pwm = MotorPwm::TURN_PWM;
        break;
    }

    if (turnRight)
    {
        _motorControl.right(pwm, pwm * MotorPwm::NUDGE_MULTIPLIER);
    }
    else
    {
        _motorControl.left(pwm, pwm * MotorPwm::NUDGE_MULTIPLIER);
    }

    delay(MotorTiming::NUDGE_STEP_MS);
}

void Navigator::_pivot(bool turnRight)
{
    uint8_t turnPwm;

    switch (_driveMode)
    {
    case DriveMode::Terrain:
        turnPwm = MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER;
        break;
    default:
        turnPwm = MotorPwm::TURN_PWM;
        break;
    }

    if (turnRight)
    {
        _motorControl.right(turnPwm, turnPwm);
    }
    else
    {
        _motorControl.left(turnPwm, turnPwm);
    }

    delay(MotorTiming::PIVOT_STEP_MS);
}
void Navigator::_arc(bool turnRight)
{
    uint8_t outerPwm;
    switch (_driveMode)
    {
    case DriveMode::Terrain:
        outerPwm = MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER;
        break;
    default:
        outerPwm = MotorPwm::STRAIGHT_PWM;
        break;
    }

    const uint8_t innerPwm = outerPwm * MotorPwm::ARC_INNER_MULTIPLIER;

    if (turnRight)
    {
        _motorControl.forward(innerPwm, outerPwm);
    }
    else
    {
        _motorControl.forward(outerPwm, innerPwm);
    }

    delay(MotorTiming::ARC_STEP_MS);
}

void Navigator::_straight()
{
    uint8_t forwardPwm;
    switch (_driveMode)
    {
    case DriveMode::Terrain:
        forwardPwm = MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER;
        break;
    default:
        forwardPwm = MotorPwm::STRAIGHT_PWM;
        break;
    }

    _motorControl.forward(forwardPwm, forwardPwm);

    if (_driveMode == DriveMode::Terrain)
    {
        return;
    }

    delay(MotorTiming::STRAIGHT_STEP_MS);
}

Color Navigator::_readColor()
{
    _motorControl.stop();
    delay(MotorTiming::SETTLE_MS);
    Color color = _colorSensor.readColor(_driveMode == DriveMode::Terrain);
    return color;
}
