//libraries
#include <Arduino.h>
#include <Debug.h>
#include <Pressure.h>
#include <DataLog.h>
#include <Altitude.h>
#include <LaunchCheck.h>

//variables
Pressure pressure;
//data_log microSD;
Altitude altitude;
LaunchCheck launchCheck;

void setup() {
  DebugInit();
  pressure.init();
  launchCheck.init();
  //microSD.log_init();
}

void loop() {
  DebugDisplay(pressure.read(), //pressure
                altitude.check(pressure.read(),launchCheck.isOnPad()), //altitude
                launchCheck.isOnPad(), //launch check
                0); //time
  //microSD.writeLogEntry(BMP.pressure_read(), altitudeBMP.altitudeCheck(BMP.pressure_read()), 0, 0);
  delay(1000);
}

