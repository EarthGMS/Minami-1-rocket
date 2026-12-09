#ifndef DataLog_h
#define DataLog_h
#include <SPI.h>
#include <SdFat.h>

class DataLog
{
    
    public:
        DataLog();
        void init();
        bool writeLogEntry(float pressure, float altitude, bool on_pad, float time);

    private:
        SPIClass sdSPI{PB15, PB14, PB13};
        SdFat SD;
};

#endif