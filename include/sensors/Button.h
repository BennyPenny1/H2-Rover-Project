#ifndef H2_ROVER_PROJECT_BUTTON_H
#define H2_ROVER_PROJECT_BUTTON_H

#include <cstdint>
#include "Arduino.h"
#include "../../.pio/libdeps/og_network_link/ArduinoLog/ArduinoLog.h"

enum class ButtonState
{
    None,
    Pressed,
    DoubleTapped,
    Held,
};

/**
 * @brief Converts ButtonState (enum) to a string
 */
inline const char* toString(ButtonState buttonState)
{
    switch (buttonState)
    {
    case ButtonState::Pressed: return "PRESSED";
    case ButtonState::Held: return "HELD";
    case ButtonState::DoubleTapped: return "DOUBLE TAPPED";
    case ButtonState::None: return "NONE";
    }

    Log.errorln("New value has been added to the ButtonState enum, it must be added to toString()'s switch");
    return "UNKNOWN";
}

/**
 * @brief Simulates a button press with a jumper cable
 */
class Button
{
public:
    Button(uint8_t pin);

    /**
     * @brief Configures the pins.
     *
     * Must call before reading whether it is pressed or not
     */
    void begin();

    /**
     * @brief Reads the button, blocking while it is down.
     *
     * Returns immediately with None if the button is up. If it is down, waits up to HOLD_MS to see whether it is
     * released (Pressed) or still down (Held).
     *
     *
     * @return The state of the button.
     */
    ButtonState getState();

    static constexpr uint16_t HOLD_WINDOW_MS = 3000; ///< Time after a press to be considered holding it down
    static constexpr uint16_t DOUBLE_TAP_WINDOW_MS = 2000; ///< Time after a release to wait for a possible second tap
    static constexpr uint8_t POLL_MS = 100; ///< Time between reading the sensor's value

private:
    bool _isDown();
    bool _doubleTapped();

    pin_size_t _pin;
};


#endif //H2_ROVER_PROJECT_BUTTON_H
