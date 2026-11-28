#include <TFT_eSPI.h>
#include <Wire.h>
#include <SPI.h>
#include <XPT2046_Touchscreen.h>

TFT_eSPI tft = TFT_eSPI();

#define TFT_BACKLIGHT 27

// Capacitive variant (GT911, I2C)
#define GT911_SDA 33
#define GT911_SCL 32
#define GT911_INT 21
#define GT911_RST 25

// Resistive variant (XPT2046, own SPI bus)
#define XPT2046_IRQ 36
#define XPT2046_CS 33
#define XPT2046_SCK 25
#define XPT2046_MISO 39
#define XPT2046_MOSI 32

XPT2046_Touchscreen ts(XPT2046_CS, XPT2046_IRQ);
SPIClass touchSPI(VSPI);

uint8_t gt911Addr = 0;

bool i2cPing(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

// GT911 picks its I2C address (0x5D or 0x14) from the INT level while RST is released
bool gt911Begin() {
  pinMode(GT911_INT, OUTPUT);
  pinMode(GT911_RST, OUTPUT);
  digitalWrite(GT911_INT, LOW);
  digitalWrite(GT911_RST, LOW);
  delay(10);
  digitalWrite(GT911_RST, HIGH);
  delay(10);
  pinMode(GT911_INT, INPUT);
  delay(60);

  Wire.begin(GT911_SDA, GT911_SCL, 400000);
  Serial.println("I2C scan:");
  for (uint8_t a = 1; a < 127; a++) {
    if (i2cPing(a)) Serial.printf("  found 0x%02X\n", a);
  }
  if (i2cPing(0x5D)) gt911Addr = 0x5D;
  else if (i2cPing(0x14)) gt911Addr = 0x14;
  return gt911Addr != 0;
}

bool gt911Read(int &x, int &y) {
  Wire.beginTransmission(gt911Addr);
  Wire.write(0x81);
  Wire.write(0x4E);
  if (Wire.endTransmission() != 0) return false;
  Wire.requestFrom(gt911Addr, (uint8_t)1);
  if (!Wire.available()) return false;
  uint8_t status = Wire.read();

  bool touched = false;
  if ((status & 0x80) && (status & 0x0F) > 0) {
    Wire.beginTransmission(gt911Addr);
    Wire.write(0x81);
    Wire.write(0x50);
    Wire.endTransmission();
    Wire.requestFrom(gt911Addr, (uint8_t)4);
    if (Wire.available() >= 4) {
      x = Wire.read();
      x |= Wire.read() << 8;
      y = Wire.read();
      y |= Wire.read() << 8;
      touched = true;
    }
  }
  if (status & 0x80) {  // acknowledge so the controller reports the next touch
    Wire.beginTransmission(gt911Addr);
    Wire.write(0x81);
    Wire.write(0x4E);
    Wire.write(0);
    Wire.endTransmission();
  }
  return touched;
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_BACKLIGHT, OUTPUT);
  digitalWrite(TFT_BACKLIGHT, HIGH);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Touch Screen Ready!", 10, 10);

  if (gt911Begin()) {
    Serial.printf("GT911 capacitive touch found at 0x%02X\n", gt911Addr);
    tft.drawString("GT911 touch found", 10, 40);
  } else {
    Serial.println("No GT911 found, trying XPT2046 resistive touch");
    Wire.end();
    touchSPI.begin(XPT2046_SCK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
    ts.begin(touchSPI);
    ts.setRotation(1);
    tft.drawString("XPT2046 touch (no GT911)", 10, 40);
  }
}

void loop() {
  int x = 0, y = 0;
  if (gt911Addr) {
    if (gt911Read(x, y)) {
      Serial.printf("Touch: x=%d, y=%d\n", x, y);
      tft.fillCircle(x, y, 4, TFT_GREEN);
    }
  } else if (ts.touched()) {
    TS_Point p = ts.getPoint();
    Serial.printf("Touch: x=%d, y=%d, z=%d\n", p.x, p.y, p.z);
  }
  delay(20);
}
