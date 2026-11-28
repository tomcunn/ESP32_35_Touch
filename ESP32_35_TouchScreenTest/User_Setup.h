// TFT_eSPI configuration for the ESP32-3248S035 (3.5" 320x480, ST7796).
// Copy this file over Arduino\libraries\TFT_eSPI\User_Setup.h (or include it from
// User_Setup_Select.h). TFT_eSPI ignores settings made in the sketch, so without this
// the display stays black.

#define ST7796_DRIVER

#define TFT_WIDTH  320
#define TFT_HEIGHT 480

#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  -1
#define TFT_BL   27
#define TFT_BACKLIGHT_ON HIGH

// Touch controller (XPT2046) shares the display SPI bus
#define TOUCH_CS 33
#define SPI_TOUCH_FREQUENCY 2500000

#define USE_HSPI_PORT

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  16000000
