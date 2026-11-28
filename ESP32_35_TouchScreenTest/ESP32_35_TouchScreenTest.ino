#include <TFT_eSPI.h>

// Touch (XPT2046) shares the display's SPI bus; TOUCH_CS 33 is set in User_Setup.h
TFT_eSPI tft = TFT_eSPI();

#define TFT_BACKLIGHT 27

// Raw XPT2046 values at the screen edges (rotation 1). Raw Y drives screen X and raw X drives
// screen Y, and both are inverted.
#define RAW_Y_AT_LEFT 3868
#define RAW_Y_AT_RIGHT 298
#define RAW_X_AT_TOP 3612
#define RAW_X_AT_BOTTOM 272

void setup() {
  Serial.begin(115200);
  pinMode(TFT_BACKLIGHT, OUTPUT);
  digitalWrite(TFT_BACKLIGHT, HIGH);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Touch Screen Ready!", 10, 10);
}

void loop() {
  uint16_t rx, ry;
  if (tft.getTouchRaw(&rx, &ry) && tft.getTouchRawZ() > 300) {
    int x = map(ry, RAW_Y_AT_LEFT, RAW_Y_AT_RIGHT, 0, tft.width() - 1);
    int y = map(rx, RAW_X_AT_TOP, RAW_X_AT_BOTTOM, 0, tft.height() - 1);
    x = constrain(x, 0, tft.width() - 1);
    y = constrain(y, 0, tft.height() - 1);
    char buf[48];
    snprintf(buf, sizeof(buf), "raw=(%4d,%4d) z=%4d", rx, ry, tft.getTouchRawZ());
    tft.drawString(buf, 10, 40);
    snprintf(buf, sizeof(buf), "screen=(%3d,%3d)    ", x, y);
    tft.drawString(buf, 10, 70);
    tft.fillCircle(x, y, 3, TFT_GREEN);
  }
  delay(20);
}
