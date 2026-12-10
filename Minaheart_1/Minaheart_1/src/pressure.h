#ifndef Prressure_h
#define Pressure_h

#include <Arduino.h>
#include <SPI.h>

class Pressure{
    public:
        Pressure();
        void init();
        float read();
    private:
        SPIClass _spiClass = SPIClass(PA7, PA6, PA5);
        SPISettings _spiSettings = SPISettings(1000000, MSBFIRST, SPI_MODE0);
        uint8_t bmpReadReg(uint8_t reg);
        void bmpWriteReg(uint8_t reg, uint8_t value);
        void bmpBurstRead(uint8_t startReg, uint8_t* buf, uint8_t len);
};

#endif