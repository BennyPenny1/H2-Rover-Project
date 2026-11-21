#include "../../include/sensors/Button.h"

#include "../../.pio/libdeps/temperature_sensor_test/ArduinoLog/ArduinoLog.h"

Button::Button(uint8_t pin)
    : _pin(pin)
{
}

void Button::begin()
{
    pinMode(_pin, INPUT_PULLUP);
}

bool Button::isPressed()
{
    if (!_begun)
    {
        Log.fatalln("Must call begin() before %s", __FUNCTION__);
        return false;
    }
    return digitalRead(_pin) == LOW;
}
