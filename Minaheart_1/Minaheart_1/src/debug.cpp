#include <Arduino.h>
#include "debug.h"

void debugInit()
{
    #ifdef RUNNING_ON_BATTERY
        return;
    #endif

    Serial.begin(115200);
    while (!Serial);
    Serial.println("Debug enabled");
}

void debugDisplay(float pressure, float altitude, bool on_pad, float time, float temperature)
{
    #ifdef RUNNING_ON_BATTERY
        return;
    #endif

    Serial.print("Pressure: "); Serial.print(pressure); Serial.println(" Pa");
    Serial.print("Altitude: "); Serial.print(altitude); Serial.println(" m");
    Serial.print("Launched?: "); Serial.println((on_pad == 1) ? "Not launched" : "Launched");
    Serial.print("Time: "); Serial.print(time); Serial.println(" ms");
    Serial.print("Temperature:"); Serial.print(temperature); Serial.println(" C");
    Serial.println("****************");
}