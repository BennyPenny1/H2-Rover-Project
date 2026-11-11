#ifndef H2_ROVER_PROJECT_BUTTON_H
#define H2_ROVER_PROJECT_BUTTON_H

#include <cstdint>
#include "Arduino.h"


class Button
{
public:
    Button(uint8_t pin);
    void begin();

    bool isPressed();

private:
    uint8_t _pin;
};


#endif //H2_ROVER_PROJECT_BUTTON_H
