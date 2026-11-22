#include "../../include/sensors/Button.h"

#include "../../.pio/libdeps/temperature_sensor_test/ArduinoLog/ArduinoLog.h"

Button::Button(pin_size_t pin)
    : _pin(pin)
{
}

void Button::begin()
{
    pinMode(_pin, INPUT_PULLUP);
}


ButtonState Button::getState()
{
    if (!_isDown())
    {
        return ButtonState::None;
    }

    const uint32_t start = millis();
    while (millis() - start < HOLD_WINDOW_MS)
    {
        if (!_isDown())
        {
            return _doubleTapped() ? ButtonState::DoubleTapped : ButtonState::Pressed;
        }
        delay(POLL_MS);
    }

    return ButtonState::Held;
}

bool Button::_isDown()
{
    return digitalRead(_pin) == LOW;
}

bool Button::_doubleTapped()
{
    const uint32_t start = millis();
    while (millis() - start < DOUBLE_TAP_WINDOW_MS)
    {
        delay(POLL_MS);

        if (_isDown())
        {
            // wait to return until they have released
            while (_isDown())
            {
                delay(POLL_MS);
            }
            return true;
        }
    }
    return false;
}