#ifndef H2_ROVER_PROJECT_LINEFOLLOWER_H
#define H2_ROVER_PROJECT_LINEFOLLOWER_H

#include "sensors/ColorSensor.h"
#include "motors/MotorCoordinator.h"

/**
 * @brief Motor PWM constants for different types of turns the navigator uses
 */
namespace MotorPwm
{
    constexpr uint8_t STRAIGHT = 95; ///< Pwm for driving straight
    constexpr uint8_t CURVE_FORWARD = 155; ///< Pwm for the motor driving forwards during a curve
    constexpr uint8_t CURVE_BACKWARD = 100; ///< Pwm for the motor driving backwards during a curve
    constexpr uint8_t PIVOT_PWM = 155; ///< Pwm for a pivot

    constexpr uint8_t STRAIGHT_TERRAIN = 215; ///< Pwm for driving straight over terrain
}

/**
 * @brief Motor timing constants for lengths of the types of turns that the navigator uses
 */
namespace MotorTiming
{
    constexpr uint16_t STRAIGHT_MS = 100; ///< How long the motor will drive straight for
    constexpr uint16_t STRAIGHT_TERRAIN_MS = 500; ///< How long the motor will drive straight for in terrain mode
    constexpr uint16_t CURVE_MS = 100; ///< How long the motor curves for
    constexpr uint16_t PIVOT_MS = 125; ///< How long the rover pivots for
    constexpr uint16_t SETTLE_MS = ColorSensor::INTEGRATION_TIME_MS * 1.5; ///< Time between steps

    /// How long to drive straight after hitting the first checkpoint when going straight towards the easy path
    constexpr uint16_t FIRST_CHECKPOINT_STRAIGHT_MS = 350;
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
     * Terrain mode uses MotorPwm::STRAIGHT_TERRAIN and MotorTiming::STRAIGHT_TERRAIN_MS for straight steps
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
        uint8_t sweepLimit = DEFAULT_SWEEP_LIMIT;
        uint8_t sweepStepsTaken = 0;
    };

    enum class TurnDirection
    {
        Straight,
        Right,
        Left
    };

    /**
     * @brief Updates the recovery state when the rover is back on the line.
     *
     * @param recoveryState state of the vehicle's recovery process
     * @param turnDirection direction of the last correction
     */
    void _onLine(RecoveryState& recoveryState, TurnDirection turnDirection);

    /**
     * @brief Attempts to get the rover back on the line when it goes off track.
     *
     * @param recoveryState state of the vehicle's recovery process
     */
    void _makeRecoveryAdjustment(RecoveryState& recoveryState);

    /**
     * @brief Turns the rover in place for one step
     *
     * Drives the wheels in opposite directions at equal power (MotorPwm::PIVOT_PWM) for MotorTiming::PIVOT_MS
     *
     * @param turnRight True to turn right, false to turn left
     */
    void _pivot(bool turnRight);

    /**
     * @brief Turns for one step with a less harsh rotation so the rover moves forward during the adjustment
     *
     * Drives the wheels in opposite directions at unequal power, so the rover creeps
     * forward as it rotates. The forward wheel uses MotorPwm::CURVE_FORWARD and the
     * backward wheel uses MotorPwm::CURVE_BACKWARD, for MotorTiming::CURVE_MS
     *
     * @param turnRight True to turn right, false to turn left
     */
    void _curve(bool turnRight);

    /**
     * @brief Drives straight forward for one step
     *
     * Uses MotorPwm::STRAIGHT for MotorTiming::STRAIGHT_MS, or MotorPwm::STRAIGHT_TERRAIN for
     * MotorTiming::STRAIGHT_TERRAIN_MS in terrain mode
     */
    void _straight();

    /**
     * @brief Stops the motors, waits for the rover to settle, then reads the color sensor
     *
     * Waits MotorTiming::SETTLE_MS so that color sensor reads are more accurate
     *
     * @return The color under the sensor
     */
    Color _readColor();

    static constexpr uint8_t DEFAULT_SWEEP_LIMIT = 4; // number of arc adjustments before declaring lost

    MotorCoordinator& _motorCoordinator;
    ColorSensor& _colorSensor;

    bool _isTerrainMode = false;
};


#endif //H2_ROVER_PROJECT_LINEFOLLOWER_H
