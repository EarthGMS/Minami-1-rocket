#include "Altitude.h"
#include <math.h>
#include <Arduino.h>
float seaLevelPresure = 101325.0f;

Altitude::Altitude()
{
}

float Altitude::check(float pressure, bool isOnPad)
{
    if (isOnPad == 1){
        seaLevelPresure = pressure;
    }
    else{
        return convert(pressure);
    }
}

float Altitude::convert(float pressure)
{
    return 44330.0 * (1.0 - pow(pressure / seaLevelPresure, 0.1903));
}
