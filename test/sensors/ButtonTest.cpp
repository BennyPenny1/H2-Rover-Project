#include <Arduino.h>

#include "ArduinoLog.h"
#include "../../include/sensors/Button.h"
#include "Pins.h"

Button button(Pins::SECOND_PHASE_BUTTON);

void setup()
{
    Serial.begin(9600);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);

    button.begin();
}

void loop()
{
    delay(500);
    if (!button.isPressed())
    {
        Log.traceln("Button wasn't pressed");
    }
    else
    {
        Log.traceln("Button was pressed");
    }
}
