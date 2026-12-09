#include <math.h>

/*file includes*/
#include "Altitude.h"

Altitude::Altitude()
{
    _launchSitePressure = 101325.0f;
}

float Altitude::check(float pressure, bool isOnPad)
{
    if (isOnPad == 1){
        _launchSitePressure = pressure;
    }
    else{
        return convert(pressure);
    }
}

float Altitude::convert(float pressure)
{
    return 44330.0 * (1.0 - pow(pressure / _launchSitePressure, 0.1903));
}
