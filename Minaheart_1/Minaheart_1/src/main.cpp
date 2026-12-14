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
DataLog dataLog; //Commented out because testing is not yet conducted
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
  dataLog.init();
}

void loop()
{
  currentTimeGap = millis();
  if((currentTimeGap - lastTimeGap) > minimumTimeGap)
  {
    debugDisplay(pressure.read(), /*pressure*/
                altitude.check(pressure.read(),launchCheck.onPad()), /*altitude*/
                launchCheck.onPad(), /*launch check*/
                millis() - lastTimeGap); //time
    dataLog.write(pressure.read(), /*pressure*/
                altitude.check(pressure.read(),launchCheck.onPad()), /*altitude*/
                launchCheck.onPad(), /*launch check*/
                millis() - lastTimeGap);
    lastTimeGap = millis();
  }
}

