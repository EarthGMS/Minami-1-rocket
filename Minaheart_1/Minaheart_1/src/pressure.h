#ifndef Pressure_h
#define Pressure_h
#include <Arduino.h>
#include <SPI.h>
#include "PortPins.h"

// #define PRESSURE_SIMULATED // comment out this line to run with a real sensor

class Pressure{
    public:
        Pressure();
        void init();
        float read();
    private:
        SPIClass _spiClass = SPIClass(PIN_BMP_MOSI, PIN_BMP_MISO, PIN_BMP_SCK);
        SPISettings _spiSettings = SPISettings(1000000, MSBFIRST, SPI_MODE0);
        uint8_t bmpReadReg(uint8_t reg);
        void bmpWriteReg(uint8_t reg, uint8_t value);
        void bmpBurstRead(uint8_t startReg, uint8_t* buf, uint8_t len);
};

#endif