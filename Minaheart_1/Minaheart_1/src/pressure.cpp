#include <SPI.h>
#include "pressure.h"

SPIClass bmpSPI(PA7, PA6, PA5);
SPISettings bmpSettings(1000000, MSBFIRST, SPI_MODE0);
#define BMP_CS PA4

pressure::pressure()
{
    
}

uint8_t bmpReadReg(uint8_t reg) {
    bmpSPI.beginTransaction(bmpSettings);
    digitalWrite(BMP_CS, LOW);
    bmpSPI.transfer(reg | 0x80);
    uint8_t value = bmpSPI.transfer(0x00);
    digitalWrite(BMP_CS, HIGH);
    bmpSPI.endTransaction();
    return value;
}

void bmpWriteReg(uint8_t reg, uint8_t value) {
    bmpSPI.beginTransaction(bmpSettings);
    digitalWrite(BMP_CS, LOW);
    bmpSPI.transfer(reg & 0x7F);
    bmpSPI.transfer(value);
    digitalWrite(BMP_CS, HIGH);
    bmpSPI.endTransaction();
}

void bmpBurstRead(uint8_t startReg, uint8_t* buf, uint8_t len) {
    bmpSPI.beginTransaction(bmpSettings);
    digitalWrite(BMP_CS, LOW);
    bmpSPI.transfer(startReg | 0x80);
    for (uint8_t i = 0; i < len; i++) buf[i] = bmpSPI.transfer(0x00);
    digitalWrite(BMP_CS, HIGH);
    bmpSPI.endTransaction();
}

void pressure::pressure_init()
{
    //Pressure sensor setup
    pinMode(BMP_CS, OUTPUT);
    digitalWrite(BMP_CS, HIGH); //Chip set HIGH (Not choosing it)
    bmpSPI.begin(); //Set up SPI
    
    bmpReadReg(0x01); // Dummy read to force the BMP580 chip into SPI communication mode
    delay(10);

    // Hardware Filter Setup
    bmpWriteReg(0x31, 0x02); // IIR filter coefficient set to 3 (Balanced response rate vs noise rejection)
    bmpWriteReg(0x36, 0x7B); // Enable pressure, OSR pressure x128, OSR temperature x8
    bmpWriteReg(0x37, 0x03); // Run in continuous sampling mode
}

float pressure::pressure_read(){
    uint8_t buf[3];
    bmpBurstRead(0x20, buf, 3);
    int32_t rawPress = ((int32_t)buf[2] << 16) | ((int32_t)buf[1] << 8) | buf[0];
    if (rawPress & 0x800000) rawPress |= 0xFF000000;
    return (double)rawPress / 64.0; //Converts to raw pressure because raw pressure is 1/64 per count value
}