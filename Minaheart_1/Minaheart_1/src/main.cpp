//libraries
#include <Arduino.h>
#include <Modules/debug/debug.h>
#include <Modules/pressure/pressure.h>
#include <Modules/data_log/data_log.h>
#include <Modules/altitude/altitude.h>

//variables
pressure BMP;
//data_log microSD;
altitude altitudeBMP;

void setup() {
  debug_init();
  BMP.pressure_init();
  //microSD.log_init();
}

void loop() {
  debug_display(BMP.pressure_read(), altitudeBMP.altitudeCheck(BMP.pressure_read()), 0, 0);
  //microSD.writeLogEntry(BMP.pressure_read(), altitudeBMP.altitudeCheck(BMP.pressure_read()), 0, 0);
  delay(1000);
}

