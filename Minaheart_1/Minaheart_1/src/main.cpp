//libraries
#include <Arduino.h>
#include <Modules/debug/debug.h>
#include <Modules/pressure/pressure.h>
#include <Modules/data_log/data_log.h>
#include <Modules/altitude/altitude.h>
#include <Modules/launch_check/rocket_launch_check.h>

//variables
pressure BMP;
//data_log microSD;
altitude altitudeBMP;
launch_check rocketLaunchCheck1;

void setup() {
  debug_init();
  BMP.pressure_init();
  rocketLaunchCheck1.launch_init();
  //microSD.log_init();
}

void loop() {
  debug_display(BMP.pressure_read(), //pressure
                altitudeBMP.altitudeCheck(BMP.pressure_read(),rocketLaunchCheck1.isOnPad()), //altitude
                rocketLaunchCheck1.isOnPad(), //launch check
                0); //time
  //microSD.writeLogEntry(BMP.pressure_read(), altitudeBMP.altitudeCheck(BMP.pressure_read()), 0, 0);
  delay(1000);
}

