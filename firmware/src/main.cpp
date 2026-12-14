#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ST7735.h>
#include "Config.h"
#include "CatRenderer.h"
#include "PetOS.h"

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  // Keep backlight off during display init to hide stale GRAM
  pinMode(TFT_BL, OUTPUT);
  analogWrite(TFT_BL, 0);

  Serial.begin(115200);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(0);
  tft.fillScreen(COL_BG);

  // Render first Wake frame into display RAM before turning on backlight
  PetOS::init();
  PetOS::update(millis());
  tft.drawRGBBitmap(0, 0, canvas.getBuffer(), SCREEN_W, SCREEN_H);

  // Now reveal the clean first frame
  analogWrite(TFT_BL, 255);
}

void loop() {
  PetOS::update(millis());
  tft.drawRGBBitmap(0, 0, canvas.getBuffer(), SCREEN_W, SCREEN_H);
  delay(25);
}