#ifndef H2_ROVER_PROJECT_LINEFOLLOWER_H
#define H2_ROVER_PROJECT_LINEFOLLOWER_H

#include "sensors/ColorSensor.h"
#include "motors/MotorCoordinator.h"

/**
 * @brief Motor PWM constants for different types of turns the navigator uses
 */
namespace MotorPwm
{
    constexpr uint8_t STRAIGHT = 105; ///< Pwm for driving straight
    constexpr uint8_t CURVE_OUTER = 105; ///< Pwm for the outside motor of a curve adjustment
    constexpr uint8_t CURVE_INNER = 75; ///< Pwm for the inside motor of a curve adjustment
    constexpr uint8_t SOFT_PIVOT_FORWARD = 155; ///< Pwm for the motor driving forwards durning a soft pivot
    constexpr uint8_t SOFT_PIVOT_BACKWARD = 100; ///< Pwm for the motor driving backwards during a soft pivot
    constexpr uint8_t PIVOT_PWM = 155; ///< Pwm for a pivot

    constexpr float STRAIGHT_TERRAIN_MULTIPLIER = 2; ///< Multiplier of the straight pwm when going over the terrain
}

static_assert(MotorPwm::STRAIGHT * MotorPwm::STRAIGHT_TERRAIN_MULTIPLIER <= 255,
              "Terrain straight PWM exceeds 255");

/**
 * @brief Motor timing constants for lengths of the types of turns that the navigator uses
 */
namespace MotorTiming
{
    constexpr uint16_t STRAIGHT_MS = 100; ///< How long the motor will drive straight for
    constexpr uint16_t STRAIGHT_TERRAIN_MS = 500;
    constexpr uint16_t CURVE_MS = 100; ///< How long the motor curves for
    constexpr uint16_t SOFT_PIVOT_MS = 100; ///< How long the motor soft pivots for
    constexpr uint16_t PIVOT_MS = 125; ///< How long the rover pivots for
    constexpr uint16_t SETTLE_MS = ColorSensor::INTEGRATION_TIME_MS * 2; ///< Time between steps

    /// How long to drive straight after hitting the first checkpoint when turning towards the medium or hard path
    constexpr  uint16_t FIRST_CHECKPOINT_TURN_MS = 350;
    /// How long to drive straight after hitting the first checkpoint when going straight towards the easy path
    constexpr  uint16_t FIRST_CHECKPOINT_STRAIGHT_MS = 350; ///<
}


/**
 * @brief Coordinator of the color sensor and motors to traverse the different paths
 */
class Navigator
{
public:
    Navigator(MotorCoordinator& motorControl, ColorSensor& colorSensor);

    /**
     * @brief Sets whether the rover is travelling in terrain mode
     *
     * Terrain mode increases the PWM values of the steps via their multiplier
     */
    void setTerrainMode(bool terrain);

    /**
     * @return Whether the rover is travelling in terrain mode
     */
    bool terrainMode() const;

    /**
     * @brief Follows the line until it senses the destination color
     *
     * This overload is for the hard path
     *
     * @param line The color to follow
     * @param destination The color that indicates the path has ended
     */
    void travelLine(Color line, Color destination);

    /**
     * @brief Follows the colors until it senses the destination color
     *
     * This overload is for the medium path
     *
     * @param right The color on the right side of the path
     * @param left The color on the left side of the path
     * @param destination The color that indicates the path has ended
     */
    void travelLine(Color right, Color left, Color destination);

    /**
     * @brief Follows the colors until it senses the destination color
     *
     * This overload is for the easy path
     *
     * @param right The color on the right side of the path
     * @param left The color on the left side of the path
     * @param center The color in the center of the path
     * @param destination The color that indicates the path has ended
     */
    void travelLine(Color right, Color left, Color center, Color destination);

    /**
     * @brief Turns the rover until it senses the destination color
     *
     * @param destination The color that indicates the rover to stop turning
     * @param turnRight Whether to turn right or left
     */
    void turnUntil(Color destination, bool turnRight);

    /**
     * @brief Drives the rover straight until it senses the destination color
     *
     * @param destination The color that indicates the rover to stop going straight
     */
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
    void _softPivot(bool turnRight);
    void _curve(bool turnRight);
    void _straight();
    Color _readColor();

    static constexpr uint8_t defaultSweepLimit = 4; // number of arc adjustments before declaring lost

    MotorCoordinator& _motorControl;
    ColorSensor& _colorSensor;

    bool _isTerrainMode = false;
};


#endif //H2_ROVER_PROJECT_LINEFOLLOWER_H
