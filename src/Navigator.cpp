#include "Navigator.h"
#include "ArduinoLog.h"


Navigator::Navigator(MotorControl& motorControl, ColorSensor& colorSensor)
    : _motorControl(motorControl), _colorSensor(colorSensor)
{
}

void Navigator::travelLine(Color right, Color left, Color straight, Color destination)
{
    bool reachedDestination = false;

    Color previousColor = Color::Unknown;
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
        else if (currentColor == right) // turn left
        {
            Log.traceln("Arcing left");
            _arc(false);
            previousColor = right;
        }
        else if (currentColor == left) // turn right
        {
            Log.traceln("Arcing right");
            _arc(true);
            previousColor = left;
        }
        else if (currentColor == straight)
        {
            Log.traceln("Going straight");
            _straight();
            previousColor = straight;
        }
        else
        {
            Log.traceln("Previous Color: %s\nPivoting %s", toString(previousColor), previousColor == left ? "right" : "left");
            _pivot(previousColor == left);
        }

        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::travelLine(Color right, Color left, Color destination)
{
    bool reachedDestination = false;

    Color previousColor = Color::Unknown;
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
        else if (currentColor == right) // turn left
        {
            Log.traceln("Arcing left");
            _arc(false);
            previousColor = right;
        }
        else if (currentColor == left) // turn right
        {
            Log.traceln("Arcing right");
            _arc(true);
            previousColor = left;
        }
        else
        {
            Log.traceln("Previous Color: %s\nPivoting %s", toString(previousColor), previousColor == left ? "right" : "left");
            _pivot(previousColor == left);
        }

        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::travelLine(Color straight, Color destination)
{
    bool reachedDestination = false;

    constexpr uint8_t DRIFT_STEPS = 2; // number of arc adjustments before declaring lost
    bool isLost = false;
    bool turnRight = true;
    uint8_t sweep = DRIFT_STEPS;
    uint8_t stepsTaken = 0;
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
            if (isLost)
            {
                turnRight = !turnRight;
                Log.infoln("Was just lost, so flipping turn direction to %s", turnRight ? "right" : "left");
            }
            isLost = false;
            sweep = DRIFT_STEPS;
            stepsTaken = 0;
            _straight();
        }
        else if (!isLost) // arc adjustment
        {
            if (stepsTaken < DRIFT_STEPS)
            {
                Log.traceln("Arcing to %s", turnRight ? "right" : "left");
                _arc(turnRight);
                stepsTaken++;
            }
            else // arc adjustments didnt work, switch to searching in place
            {
                isLost = true;
                turnRight = !turnRight;
                Log.traceln("Determined Rover is lost. Sweep Direction: %s", turnRight ? "right" : "left");
                stepsTaken = 0;
            }
        }
        else // lost so sweep in place
        {
            if (stepsTaken < sweep)
            {
                Log.traceln("Sweeping to the %s", turnRight ? "right" : "left");
                _pivot(turnRight);
                stepsTaken++;
            }
            else // sweep the other direction and widen the number of steps
            {
                turnRight = !turnRight;
                sweep++;
                stepsTaken = 0;
                Log.traceln("Sweeping in other direction. Direction: %s, Sweep Steps: %i", turnRight ? "right" : "left",
                          sweep);
            }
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
            break;
        }
        else // need to turn more
        {
            Log.traceln("Pivoting %s", turnRight ? "right" : "left");

            _pivot(turnRight);
        }
        Log.traceln("---------end of iteration-----------");
    }
}

void Navigator::setDriveMode(DriveMode driveMode)
{
    _driveMode = driveMode;
}

DriveMode Navigator::driveMode()
{
    return _driveMode;
}


void Navigator::_arc(bool turnRight)
{
    uint8_t forwardPwm, turnPwm;

    switch (_driveMode)
    {
    case DriveMode::Terrain:
        forwardPwm = MotorPwm::STRAIGHT_PWM * MotorPwm::STRAIGHT_OBSTACLE_MULTIPLIER;
        turnPwm = MotorPwm::TURN_PWM * MotorPwm::TURN_OBSTACLE_MULTIPLIER;
        break;
    default:
        forwardPwm = MotorPwm::STRAIGHT_PWM;
        turnPwm = MotorPwm::TURN_PWM;
        break;
    }

    if (turnRight)
    {
        _motorControl.forward(forwardPwm, turnPwm);
    }
    else
    {
        _motorControl.forward(turnPwm, forwardPwm);
    }

    delay(MotorTiming::ARC_STEP_MS);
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
        _motorControl.right(turnPwm);
    }
    else
    {
        _motorControl.left(turnPwm);
    }

    delay(MotorTiming::PIVOT_STEP_MS);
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
    delay(MotorTiming::STRAIGHT_STEP_MS);
}

Color Navigator::_readColor()
{
    _motorControl.stop();
    delay(MotorTiming::SETTLE_MS);

    Color color = _colorSensor.readColor();
    return color;
}
