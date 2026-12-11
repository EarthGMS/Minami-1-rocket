#ifndef PortPins_h
#define PortPins_h

/*
WeAct STM32F411CEU6 Black Pill V3.0 Pinout Notes (48-pin UFQFPN48)
PORT    I/O   5V-TOL  ADC     NOTES
PA0     Y/Y   No      ADC1_0  Connected to on-board KEY user button (active LOW) & WKUP
PA1     Y/Y   No      ADC1_1  
PA2     Y/Y   No      ADC1_2  Default USART2_TX
PA3     Y/Y   No      ADC1_3  Default USART2_RX
PA4     Y/Y   No      ADC1_4  Default SPI1_NSS (Also pads for unpopulated bottom SPI Flash CS)
PA5     Y/Y   No      ADC1_5  Default SPI1_SCK (Also pads for unpopulated bottom SPI Flash SCK)
PA6     Y/Y   Yes     ADC1_6  Default SPI1_MISO (Also pads for unpopulated bottom SPI Flash DO)
PA7     Y/Y   Yes     ADC1_7  Default SPI1_MOSI (Also pads for unpopulated bottom SPI Flash DI)
PA8     Y/Y   Yes     -       
PA9     Y/Y   Yes     -       Default USART1_TX (Used for Serial/UART bootloader mode)
PA10    Y/Y   Yes     -       Default USART1_RX (Used for Serial/UART bootloader mode)
PA11    Y/Y   Yes     -       USB_DM (Leave free if using USB-C Serial / DFU / HID bootloader)
PA12    Y/Y   Yes     -       USB_DP (Leave free if using USB-C Serial / DFU / HID bootloader)
PA13    Y/Y   Yes     -       SWDIO (On bottom 4-pin SWD debug header, not side headers)
PA14    Y/Y   Yes     -       SWCLK (On bottom 4-pin SWD debug header, not side headers)
PA15    Y/Y   Yes     -       

PB0     Y/Y   No      ADC1_8  
PB1     Y/Y   No      ADC1_9  
PB2     Y/Y   Yes     -       BOOT1 (Pulled LOW via 10k resistor on V3.0; safe to use as GPIO)
PB3     Y/Y   Yes     -       SWO / JTAG JTDO
PB4     Y/Y   Yes     -       JTAG NJTRST
PB5     Y/Y   Yes     -       
PB6     Y/Y   Yes     -       Default I2C1_SCL
PB7     Y/Y   Yes     -       Default I2C1_SDA
PB8     Y/Y   Yes     -       Alt I2C1_SCL
PB9     Y/Y   Yes     -       Alt I2C1_SDA
PB10    Y/Y   Yes     -       Default I2C2_SCL (Note: PB11 does not exist on UFQFPN48)
PB12    Y/Y   Yes     -       Default SPI2_NSS (CS)
PB13    Y/Y   Yes     -       Default SPI2_SCK
PB14    Y/Y   Yes     -       Default SPI2_MISO
PB15    Y/Y   Yes     -       Default SPI2_MOSI

PC13    Y/Y   No      -       On-board blue LED (active LOW). Max 3mA sink/source!
PC14    Y/Y   No      -       Connected to 32.768kHz RTC crystal (OSC32_IN). Do not use!
PC15    Y/Y   No      -       Connected to 32.768kHz RTC crystal (OSC32_OUT). Do not use!
*/

// --- Port A ---
#define PIN_LAUNCH_SW    PA0  // Active LOW with INPUT_PULLUP (also onboard KEY button)
// PA1 free  // ADC1_1
// PA2 free  // ADC1_2
// PA3 free  // ADC1_3
// PA4 free  // ADC1_4
// PA5 free  // ADC1_5
// PA6 free  // ADC1_6
// PA7 free  // ADC1_7
// PA8 free
// PA9 free
// PA10 free
// PA11 free // (see notes: USB D-)
// PA12 free // (see notes: USB D+)
// PA15 free

// --- Port B ---
// PB0 free  // ADC1_8
// PB1 free  // ADC1_9
// PB2 free  // (see notes: BOOT1)
// PB3 free
#define PIN_BMP_CS       PA4  // SPI1_NSS
#define PIN_BMP_SCK      PA5  // SPI1_SCK
#define PIN_BMP_MISO     PA6  // SPI1_MISO
#define PIN_BMP_MOSI     PA7  // SPI1_MOSI
// PB8 free
// PB9 free
// PB10 free
#define PIN_SD_CS        PB12 // SPI2_NSS
#define PIN_SD_SCK       PB13 // SPI2_SCK
#define PIN_SD_MISO      PB14 // SPI2_MISO
#define PIN_SD_MOSI      PB15 // SPI2_MOSI

// --- Port C ---
#define PIN_LED_ONBOARD  PC13 // Active LOW (see notes: 3mA limit)
// PC14 unavailable (see notes: 32.768kHz crystal)
// PC15 unavailable (see notes: 32.768kHz crystal)

#endif
