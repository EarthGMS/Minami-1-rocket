#include <SPI.h>
#include <SdFat.h>
#include "DataLog.h"
#include "PortPins.h"

#define DEBUG_LED_ON 0
#define DEBUG_LED_OFF 1

DataLog::DataLog()
{
}

bool DataLog::init()
{
    // Configure chip select for the SD card
    pinMode(PIN_SD_CS, OUTPUT);
    digitalWrite(PIN_SD_CS, HIGH); //CS set HIGH (Not selecting it, that requires a LOW)

    // Set up SDI for the SD card
    _spiClass.begin(); 
    SdSpiConfig config(PIN_SD_CS, DEDICATED_SPI, SD_SCK_MHZ(10), &_spiClass);

    // Initialise the SD card file system
    if (!_sdFat.begin(config)) {
        Serial.println("SD initialization failed");
        _initialized = false;
        return false;
    }

    // Create file if missing, or append to end if it already exists
    if (!_dataFile.open(_dataFileName, O_WRONLY | O_CREAT | O_APPEND)) {
        Serial.println("Failed to open " + String(_dataFileName));
        _initialized = false;
        return false;
    }

    // Write CSV column headers only if the file is brand new (0 bytes)
    if (_dataFile.fileSize() == 0) {
        _dataFile.println("Time_s,Pressure_Pa,Altitude_m,On pad,Temperature_C");
    }

    // Immediately register the file (and optional header) on the SD card
    if (!_dataFile.sync()) {
        Serial.println("Initial sync failed");
        _initialized = false;
        return false;
    }

    Serial.println("microSD initialization successful");
    _initialized = true;
    pinMode(PIN_LED_ONBOARD, OUTPUT);
    digitalWrite(PIN_LED_ONBOARD, DEBUG_LED_ON);
    return true;
}

bool DataLog::write(float pressure, float altitude, bool on_pad, float time, float temperature)
{
    if(!_initialized) return false;

    // Format as a single comma-separated row for .csv compatibility
    _dataFile.print(time, 2);
    _dataFile.print(",");
    _dataFile.print(pressure, 2);
    _dataFile.print(",");
    _dataFile.print(altitude, 2);
    _dataFile.print(",");
    _dataFile.print((on_pad) ? "On Pad" : "Not on pad");
    _dataFile.print(",");
    _dataFile.println(temperature);

    // Flash LED to indicate the code is running
    digitalWrite(PIN_LED_ONBOARD, DEBUG_LED_ON); // Does nothing first time after call to DataLog::init() which turned it on
    delay(10);
    digitalWrite(PIN_LED_ONBOARD, DEBUG_LED_OFF);

    // Flush RAM buffer and update FAT table so data survives sudden power loss
    return _dataFile.sync();
}