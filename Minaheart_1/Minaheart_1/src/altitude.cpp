#include "Altitude.h"
#include <math.h>
#include <Arduino.h>

Altitude::Altitude()
{
    _seaLevelPresure = 101325.0f;
}

float Altitude::check(float pressure, bool isOnPad)
{
    if (isOnPad == 1){
        _seaLevelPresure = pressure;
    }
    else{
        return convert(pressure);
    }
}

float Altitude::convert(float pressure)
{
    return 44330.0 * (1.0 - pow(pressure / _seaLevelPresure, 0.1903));
}
