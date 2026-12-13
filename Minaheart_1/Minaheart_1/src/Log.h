#ifndef Log_h
#define Log_h
#include <SPI.h>
#include <SdFat.h>
#include "PortPins.h"

class Log
{
    public:
        Log();
        bool init(); // Returns false if init failed
        bool write(float pressure, float altitude, bool on_pad, float time);

    private:
        SPIClass _spiClass{PIN_SD_MOSI, PIN_SD_MISO, PIN_SD_SCK};
        SdFat _sdFat;
        FsFile _dataFile;         
        bool _initialized = false;
        const char* _dataFileName = "flight_today.csv";
};

#endif