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
    ButtonState buttonState = button.getState();
    Log.infoln("Button State: %s", toString(buttonState));
}
