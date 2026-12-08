#include <SPI.h>
#include "data_log.h"
#include <SdFat.h>

#define SD_CS PB13
SPIClass sdSPI(PB15, PB14, PB13);
SdFat SD;

data_log::data_log()
{

}

void data_log::log_init()
{
    pinMode(SD_CS, OUTPUT); //SD card CS setup
    digitalWrite(SD_CS, HIGH); //Chip set HIGH (Not choosing it)
    sdSPI.begin(); //Set up SD card

    SdSpiConfig config(SD_CS, DEDICATED_SPI, SD_SCK_MHZ(10), &sdSPI); //Config the SD SPI
    if (!SD.begin(config)) { //Check if the config is successful
        Serial.println("SD initialization failed");
    }
}

bool data_log::writeLogEntry(float pressure, float altitude, bool on_pad, float time)
{
    File log = SD.open("flight_today.csv", FILE_WRITE);
    if (log) {
        log.print("Pressure: "); log.print(pressure); log.println(" Pa");
        log.print("Altitude: "); log.print(altitude); log.println(" m");
        log.print("Launched?: "); log.println((on_pad == 1) ? "Not launched" : "Launched");
        log.print("Time: "); log.print(time); log.println(" s");
    }
}