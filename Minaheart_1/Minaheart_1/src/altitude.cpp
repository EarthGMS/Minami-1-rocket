#include "Altitude.h"
#include <math.h>
#include <Arduino.h>
float SEA_LEVEL_PRESSURE_PA = 101325.0f;

Altitude::Altitude()
{
}

float Altitude::altitudeCheck(float pressure, bool isOnPad){
    if (isOnPad == 1){
        SEA_LEVEL_PRESSURE_PA = pressure;
    }
    else{
        return readAltitude(pressure);
    }
}

float Altitude::readAltitude(float pressure){
    return 44330.0 * (1.0 - pow(pressure / SEA_LEVEL_PRESSURE_PA, 0.1903));
}
