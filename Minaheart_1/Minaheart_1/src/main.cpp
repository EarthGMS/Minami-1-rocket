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
  /*local variables*/
  const uint64_t _minMsGap = 1000; //put static to keep its value
  uint64_t _currentMs;
  static uint64_t _lastMs;

  _currentMs = millis();
  if((_currentMs - _lastMs) >= _minMsGap)
  {
    float _pressureValue = pressure.read();
    float temperatureValue = pressure.readTemperature();
    _currentMs = millis();
    debugDisplay(_pressureValue, /*pressure*/
                altitude.check(_pressureValue, launchCheck.onPad()), /*altitude*/
                launchCheck.onPad(), /*launch check*/
                _currentMs - _lastMs, /*time gap*/
                temperatureValue); /* temperature */
        
    dataLog.write(_pressureValue, /*pressure*/
                altitude.check(_pressureValue, launchCheck.onPad()), /*altitude*/
                launchCheck.onPad(), /*launch check*/
                _currentMs, /*elapsed time*/
                temperatureValue); /* temperature */
    _lastMs = millis();
  }
}

