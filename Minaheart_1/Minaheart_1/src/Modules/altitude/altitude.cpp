#include "Altitude.h"
#include <math.h>
#define SEA_LEVEL_PRESSURE_PA 101325.0f

altitude::altitude()
{
}

float altitude::altitudeCheck(float pressure){
    return readAltitude(pressure);
}

float altitude::readAltitude(float pressure){
    return 44330.0 * (1.0 - pow(pressure / SEA_LEVEL_PRESSURE_PA, 0.1903));
}
