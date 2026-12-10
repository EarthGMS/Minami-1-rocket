#ifndef Log_h
#define Log_h
#include <SPI.h>
#include <SdFat.h>

class Log
{
    public:
        Log();
        void init();
        bool write(float pressure, float altitude, bool on_pad, float time);

    private:
        SPIClass _spiClass{PB15, PB14, PB13};
        SdFat _sdFat;
};

#endif