#include "Navigator.h"
#include "ArduinoLog.h"


Navigator::Navigator(MotorCoordinator& motorControl, ColorSensor& colorSensor)
    : _motorCoordinator(motorControl), _colorSensor(colorSensor)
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
            _curve(false);
            _onLine(recoveryState, TurnDirection::Left);
        }
        else if (currentColor == left)
        {
            Log.traceln("Nudging right");
            _curve(true);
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
    Color currentColor;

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
    Color currentColor;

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

    Color currentColor;

    while (!reachedDestination) // turn incrementally until destination color is found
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

    Color currentColor;

    while (!reachedDestination) // drive straight incrementally until destination color is found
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

    recoveryState.isLost = false;
    recoveryState.sweepLimit = DEFAULT_SWEEP_LIMIT;
    recoveryState.sweepStepsTaken = 0;
}


void Navigator::_makeRecoveryAdjustment(RecoveryState& recoveryState)
{
    if (!recoveryState.isLost)
    {
        if (recoveryState.sweepStepsTaken < DEFAULT_SWEEP_LIMIT)
        {
            Log.traceln("Pivoting to %s", recoveryState.sweepRight ? "right" : "left");
            _pivot(recoveryState.sweepRight);
            recoveryState.sweepStepsTaken++;
            return;
        }
        // adjustments towards current direction didn't work, switch to searching in place
        recoveryState.isLost = true;
        recoveryState.sweepRight = !recoveryState.sweepRight; // first sweep goes against the last correction
        recoveryState.sweepStepsTaken = 0;
        Log.traceln("Determined Rover is lost. Sweep Direction: %s", recoveryState.sweepRight ? "right" : "left");
    }
    else if (recoveryState.sweepStepsTaken >= recoveryState.sweepLimit)
    {
        // sweep in current direction failed, go other way
        recoveryState.sweepRight = !recoveryState.sweepRight;
        recoveryState.sweepLimit += DEFAULT_SWEEP_LIMIT;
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


void Navigator::_curve(bool turnRight)
{
    const int16_t forwardPwm = MotorPwm::CURVE_FORWARD;
    const int16_t backwardPwm = MotorPwm::CURVE_BACKWARD;

    if (turnRight)
    {
        _motorCoordinator.drive(forwardPwm, -backwardPwm, MotorTiming::CURVE_MS);
    }
    else
    {
        _motorCoordinator.drive(-backwardPwm, forwardPwm, MotorTiming::CURVE_MS);
    }
}

void Navigator::_pivot(bool turnRight)
{
    const int16_t pwm = MotorPwm::PIVOT_PWM;

    if (turnRight)
    {
        _motorCoordinator.drive(pwm, -pwm, MotorTiming::PIVOT_MS);
    }
    else
    {
        _motorCoordinator.drive(-pwm, pwm, MotorTiming::PIVOT_MS);
    }
}

void Navigator::_straight()
{
    const uint8_t pwm = _isTerrainMode ? MotorPwm::STRAIGHT_TERRAIN : MotorPwm::STRAIGHT;
    const uint16_t timeMs = _isTerrainMode ? MotorTiming::STRAIGHT_TERRAIN_MS : MotorTiming::STRAIGHT_MS;

    _motorCoordinator.drive(pwm, pwm, timeMs);
}

Color Navigator::_readColor()
{
    _motorCoordinator.stop();
    delay(MotorTiming::SETTLE_MS);
    return ColorMatching::classify(ColorMatching::normalize(_colorSensor.getReading()));
}
