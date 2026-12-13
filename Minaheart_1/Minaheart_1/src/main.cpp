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

/*variables*/
const unsigned long minimumTimeGap = 1000;
unsigned long currentTimeGap = 0;
unsigned long lastTimeGap = 0;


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
  currentTimeGap = millis();
  if((currentTimeGap - lastTimeGap) > minimumTimeGap)
  {
    debugDisplay(pressure.read(), /*pressure*/
                altitude.check(pressure.read(),launchCheck.onPad()), /*altitude*/
                launchCheck.onPad(), /*launch check*/
                0); //time
    //log.write(pressure.read(), altitude.check(BMP.pressure_read()), 0, 0);
    lastTimeGap = millis();
  }
}

