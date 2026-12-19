#ifndef DataLog_h
#define DataLog_h
#include <SPI.h>
#include <SdFat.h>
#include "PortPins.h"

class DataLog
{
    public:
        DataLog();
        bool init(); // Returns false if init failed
        bool write(float pressure, float altitude, bool on_pad, float time, float temperature);

    private:
        SPIClass _spiClass{PIN_SD_MOSI, PIN_SD_MISO, PIN_SD_SCK};
        SdFat _sdFat;
        FsFile _dataFile;         
        bool _initialized = false;
        const char* _dataFileName = "flight_today.csv";
};

#endif