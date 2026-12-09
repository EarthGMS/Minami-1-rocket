//libraries
#include <Arduino.h>
#include <Debug.h>
#include <Pressure.h>
#include <DataLog.h>
#include <Altitude.h>
#include <LaunchCheck.h>

//variables
Pressure pressure;
//DataLog dataLog;
Altitude altitude;
LaunchCheck launchCheck;

void setup()
{
  //Initialize modules
  DebugInit();
  pressure.init();
  launchCheck.init();
  //dataLog.log_init();
}

void loop()
{
  DebugDisplay(pressure.read(), //pressure
                altitude.check(pressure.read(),launchCheck.isOnPad()), //altitude
                launchCheck.isOnPad(), //launch check
                0); //time
  //dataLog.write(pressure.read(), altitude.check(BMP.pressure_read()), 0, 0);
  delay(1000);
}

