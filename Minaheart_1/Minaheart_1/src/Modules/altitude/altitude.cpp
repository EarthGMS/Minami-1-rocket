#include "Altitude.h"
#include <math.h>
#include <Arduino.h>
float SEA_LEVEL_PRESSURE_PA = 101325.0f;

altitude::altitude()
{
}

float altitude::altitudeCheck(float pressure, bool isOnLaunch){
    if (isOnLaunch == 0){
        SEA_LEVEL_PRESSURE_PA = pressure;
    }
    else{
        return readAltitude(pressure);
    }
}

float altitude::readAltitude(float pressure){
    return 44330.0 * (1.0 - pow(pressure / SEA_LEVEL_PRESSURE_PA, 0.1903));
}
