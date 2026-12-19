#include <SPI.h>
#include "Pressure.h"
#include "PortPins.h"

Pressure::Pressure()
{
}

void Pressure::init()
{
    //Pressure sensor setup
    pinMode(PIN_BMP_CS, OUTPUT);
    digitalWrite(PIN_BMP_CS, HIGH); //Chip set HIGH (Not choosing it)
    _spiClass.begin(); //Set up SPI
    
    bmpReadReg(0x01); // Dummy read to force the BMP580 chip into SPI communication mode
    delay(10);

    // Hardware Filter Setup
    bmpWriteReg(0x31, 0x02); // IIR filter coefficient set to 3 (Balanced response rate vs noise rejection)
    bmpWriteReg(0x36, 0x7B); // Enable pressure, OSR pressure x128, OSR temperature x8
    bmpWriteReg(0x37, 0x03); // Run in continuous sampling mode
}

float Pressure::read()
{  
    uint8_t buf[3];
    bmpBurstRead(0x20, buf, 3);
    int32_t rawPress = ((int32_t)buf[2] << 16) | ((int32_t)buf[1] << 8) | buf[0];
    if (rawPress & 0x800000) rawPress |= 0xFF000000;
    return rawPress / 64.0; //Converts to raw pressure because raw pressure is 1/64 per count value
}

float Pressure::readTemperature()
{
    uint8_t buf[3];
    bmpBurstRead(0x1D, buf, 3);

    int32_t rawTemp = ((int32_t)buf[2] << 16) |
                      ((int32_t)buf[1] << 8) |
                      buf[0];

    if (rawTemp & 0x800000) rawTemp |= 0xFF000000;

    return rawTemp / 65536.0;
}

uint8_t Pressure::bmpReadReg(uint8_t reg) 
{
    Pressure::_spiClass.beginTransaction(_spiSettings);
    digitalWrite(PIN_BMP_CS, LOW);
    _spiClass.transfer(reg | 0x80);
    uint8_t value = _spiClass.transfer(0x00);
    digitalWrite(PIN_BMP_CS, HIGH);
    _spiClass.endTransaction();
    return value;
}

void Pressure::bmpWriteReg(uint8_t reg, uint8_t value) 
{
    _spiClass.beginTransaction(_spiSettings);
    digitalWrite(PIN_BMP_CS, LOW);
    _spiClass.transfer(reg & 0x7F);
    _spiClass.transfer(value);
    digitalWrite(PIN_BMP_CS, HIGH);
    _spiClass.endTransaction();
}

void Pressure::bmpBurstRead(uint8_t startReg, uint8_t* buf, uint8_t len) 
{
    _spiClass.beginTransaction(_spiSettings);
    digitalWrite(PIN_BMP_CS, LOW);
    _spiClass.transfer(startReg | 0x80);
    for (uint8_t i = 0; i < len; i++) buf[i] = _spiClass.transfer(0x00);
    digitalWrite(PIN_BMP_CS, HIGH);
    _spiClass.endTransaction();
}
