/*libraries*/
#include <Arduino.h>

/*class includes*/
#include "Debug.h"
#include "Pressure.h"
#include "Log.h"
#include "Altitude.h"
#include "LaunchCheck.h"

/*Class instances*/
Pressure pressure;
//Log log; //Commented out because testing is not yet conducted
Altitude altitude;
LaunchCheck launchCheck;

void setup()
{
  /*Initialize modules*/
  debugInit();
  pressure.init();
  launchCheck.init();
  //log.init();
}

void loop()
{
  debugDisplay(pressure.read(), /*pressure*/
                altitude.check(pressure.read(),launchCheck.onPad()), /*altitude*/
                launchCheck.onPad(), /*launch check*/
                0); //time
  //log.write(pressure.read(), altitude.check(BMP.pressure_read()), 0, 0);
  delay(1000);
}

