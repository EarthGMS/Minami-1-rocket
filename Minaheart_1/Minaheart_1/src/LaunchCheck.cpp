#include <Arduino.h>
#include "LaunchCheck.h"
#include "PortPins.h"

LaunchCheck::LaunchCheck()
{
}

void LaunchCheck::init()
{
    pinMode(PIN_LAUNCH_SW, INPUT_PULLUP);
}

bool LaunchCheck::onPad()
{
    return digitalRead(PIN_LAUNCH_SW);
}