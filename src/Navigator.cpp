#include "Navigator.h"
#include "ArduinoLog.h"


Navigator::Navigator(MotorCoordinator& motorControl, ColorSensor& colorSensor)
    : _motorControl(motorControl), _colorSensor(colorSensor)
{
}

void Navigator::travelLine(Color right, Color left, Color center, Color destination)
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
        else if (currentColor == center)
        {
            Log.traceln("Going straight");
            _straight();
            _onLine(recoveryState, TurnDirection::Straight);
        }
        else if (currentColor == right)
        {
            Log.traceln("Nudging left");
            _softPivot(false);
            _onLine(recoveryState, TurnDirection::Left);
        }
        else if (currentColor == left)
        {
            Log.traceln("Nudging right");
            _softPivot(true);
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
            _curve(turnRight);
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

void Navigator::travelLine(Color line, Color destination)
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
        else if (currentColor == line)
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
            _softPivot(recoveryState.sweepRight);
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

void Navigator::setTerrainMode(bool terrainMode)
{
    _isTerrainMode = terrainMode;
}

bool Navigator::terrainMode() const
{
    return _isTerrainMode;
}


void Navigator::_softPivot(bool turnRight)
{
    uint8_t forwardPwm = MotorPwm::SOFT_PIVOT_FORWARD;
    uint8_t backwardPwm = MotorPwm::SOFT_PIVOT_BACKWARD;

    if (turnRight)
    {
        _motorControl.right(forwardPwm, backwardPwm);
    }
    else
    {
        _motorControl.left(forwardPwm, backwardPwm);
    }

    delay(MotorTiming::SOFT_PIVOT_MS);
}

void Navigator::_pivot(bool turnRight)
{
    if (turnRight)
    {
        _motorControl.right(MotorPwm::PIVOT_PWM, MotorPwm::PIVOT_PWM);
    }
    else
    {
        _motorControl.left(MotorPwm::PIVOT_PWM, MotorPwm::PIVOT_PWM);
    }

    delay(MotorTiming::PIVOT_MS);
}

void Navigator::_curve(bool turnRight)
{
    if (turnRight)
    {
        _motorControl.forward(MotorPwm::CURVE_INNER, MotorPwm::CURVE_OUTER);
    }
    else
    {
        _motorControl.forward(MotorPwm::CURVE_OUTER, MotorPwm::CURVE_INNER);
    }

    delay(MotorTiming::CURVE_MS);
}

void Navigator::_straight()
{
    uint8_t forwardPwm = _isTerrainMode ? MotorPwm::STRAIGHT * MotorPwm::STRAIGHT_TERRAIN_MULTIPLIER : MotorPwm::STRAIGHT;
    uint16_t delayMs = _isTerrainMode ? MotorPwm::STRAIGHT * MotorPwm::STRAIGHT_TERRAIN_MULTIPLIER : MotorPwm::STRAIGHT;

    _motorControl.forward(forwardPwm, forwardPwm);

    delay(delayMs);
}

Color Navigator::_readColor()
{
    _motorControl.stop();
    delay(MotorTiming::SETTLE_MS);
    Color color = normalizedRgbcToColor(normalizeRawRgbc(_colorSensor.getReading()));
    return color;
}
