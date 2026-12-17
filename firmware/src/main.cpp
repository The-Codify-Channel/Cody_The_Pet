#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ST7789.h>
#include "Config.h"
#include "CatRenderer.h"
#include "PetOS.h"

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

void drawScaledCanvas() {
  // Scaled animations to 240 x 300, centred on a 240 x 320 display
  const int dstW = 240;
  const int dstH = 300;
  const int dstY = 10;

  // One row of output pixels
  uint16_t outputLine[dstW];

  // Original 128 x 160 canvas pixel data
  const uint16_t* source = canvas.getBuffer();

  tft.startWrite();
  tft.setAddrWindow(0, dstY, dstW, dstH);

  for (int y = 0; y < dstH; y++) {
    int srcY = (y * SCREEN_H) / dstH;

    for (int x = 0; x < dstW; x++) {
      int srcX = (x * SCREEN_W) / dstW;

      outputLine[x] = source[srcY * SCREEN_W + srcX];
    }

    tft.writePixels(outputLine, dstW);
  }

  tft.endWrite();
}


void setup() {
  // Keep backlight off during display init to hide stale GRAM
  pinMode(TFT_BL, OUTPUT);
  analogWrite(TFT_BL, 0);

  Serial.begin(115200);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.init(240, 320);
  tft.setSPISpeed(40000000);
  tft.invertDisplay(true);
  tft.setRotation(2);
  tft.fillScreen(COL_BG);

  // Render first Wake frame into display RAM before turning on backlight
  PetOS::init();
  PetOS::update(millis());
  drawScaledCanvas();

  // Now reveal the clean first frame
  analogWrite(TFT_BL, 255);
}

void loop() {
  PetOS::update(millis());
  drawScaledCanvas();
  // delay(25); Removed, unneeded with scaled anim taking ~100ms/frame
}
