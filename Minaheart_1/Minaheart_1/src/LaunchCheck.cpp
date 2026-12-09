#include <Arduino.h>
#include "LaunchCheck.h"

LaunchCheck::LaunchCheck()
{

}

void LaunchCheck::init()
{
    pinMode(PA0, INPUT_PULLUP);
}

bool LaunchCheck::isOnPad()
{
    return digitalRead(PA0);
}