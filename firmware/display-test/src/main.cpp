
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ST7789.h>

// Display GPIO assignments
#define TFT_CS   7
#define TFT_DC   3
#define TFT_RST  5
#define TFT_MOSI 6
#define TFT_SCLK 4
#define TFT_BL   10

// Create the display object
Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);

void setup()
{
    Serial.begin(115200);

    // Keep the backlight off during initialisation
    pinMode(TFT_BL, OUTPUT);
    analogWrite(TFT_BL, 0);

    // Initialise SPI using our GPIO assignments
    SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

    // Initialise the ST7789
    tft.init(240, 320);
    tft.setRotation(0);

    // Draw some colour bands
    tft.fillScreen(ST77XX_BLACK);

    tft.fillRect(0, 0, 240, 64, ST77XX_RED);
    tft.fillRect(0, 64, 240, 64, ST77XX_GREEN);
    tft.fillRect(0, 128, 240, 64, ST77XX_BLUE);
    tft.fillRect(0, 192, 240, 64, ST77XX_WHITE);
    tft.fillRect(0, 256, 240, 64, ST77XX_BLACK);

    // Add some identifying text
    tft.setTextColor(ST77XX_YELLOW);
    tft.setTextSize(2);
    tft.setCursor(10, 280);
    tft.print("Cody display test");

    // Turn on the backlight
    analogWrite(TFT_BL, 255);

    Serial.println("ST7789 initialised.");
}

void loop()
{
    // Nothing to do yet
}
