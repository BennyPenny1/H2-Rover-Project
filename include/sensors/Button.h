#ifndef H2_ROVER_PROJECT_BUTTON_H
#define H2_ROVER_PROJECT_BUTTON_H

#include <cstdint>
#include "Arduino.h"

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
     * @return Whether or not the button has been pressed
     */
    bool isPressed();

private:
    uint8_t _pin;
    bool _begun = false;
};


#endif //H2_ROVER_PROJECT_BUTTON_H
