#include <SPI.h>
#include "pressure.h"

SPIClass bmpSPI(PA7, PA6, PA5);
#define BMP_CS PA4

pressure::pressure()
{
    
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

}