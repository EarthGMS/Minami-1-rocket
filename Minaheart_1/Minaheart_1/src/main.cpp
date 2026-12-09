/*libraries*/
#include <Arduino.h>

/*class includes*/
#include "Debug.h"
#include "Pressure.h"
#include "DataLog.h"
#include "Altitude.h"
#include "LaunchCheck.h"

/*Class instances*/
Pressure pressure;
//DataLog dataLog; //Commented out because testing is not yet conducted
Altitude altitude;
LaunchCheck launchCheck;

void setup()
{
  /*Initialize modules*/
  debugInit();
  pressure.init();
  launchCheck.init();
  //dataLog.init();
}

void loop()
{
  debugDisplay(pressure.read(), /*pressure*/
                altitude.check(pressure.read(),launchCheck.isOnPad()), /*altitude*/
                launchCheck.isOnPad(), /*launch check*/
                0); //time
  //dataLog.write(pressure.read(), altitude.check(BMP.pressure_read()), 0, 0);
  delay(1000);
}

