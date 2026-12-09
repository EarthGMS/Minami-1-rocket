#include <SPI.h>
#include <SdFat.h>
#include "Log.h"

#define SD_CS PB13
SPIClass sdSPI(PB15, PB14, PB13);
SdFat SD;

Log::Log()
{

}

void Log::init()
{
    pinMode(SD_CS, OUTPUT); //SD card CS setup
    digitalWrite(SD_CS, HIGH); //Chip set HIGH (Not choosing it)
    sdSPI.begin(); //Set up SD card

    SdSpiConfig config(SD_CS, DEDICATED_SPI, SD_SCK_MHZ(10), &sdSPI); //Config the SD SPI
    if (!SD.begin(config)) { //Check if the config is successful
        Serial.println("SD initialization failed");
    }
}

bool Log::write(float pressure, float altitude, bool on_pad, float time)
{
    File file = SD.open("flight_today.csv", FILE_WRITE);
    if (file) {
        file.print("Pressure: "); file.print(pressure); file.println(" Pa");
        file.print("Altitude: "); file.print(altitude); file.println(" m");
        file.print("Launched?: "); file.println((on_pad == 1) ? "Not launched" : "Launched");
        file.print("Time: "); file.print(time); file.println(" s");
    }
    return 0; //Added for it to return something for a function, will be changed or revised later
}