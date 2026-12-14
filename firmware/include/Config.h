#pragma once
#include <Arduino.h>

// Display SPI pins
#define TFT_CS   7
#define TFT_DC   3
#define TFT_RST  5
#define TFT_MOSI 6
#define TFT_SCLK 4
#define TFT_BL   10

// Screen dimensions
#define SCREEN_W 128
#define SCREEN_H 160

// Cyber-Cat Mecha Monitor Palette (RGB565)
#define COL_BG           0x0000  // Pure black background
#define COL_SHELL_WHITE  0xEF7D  // Crisp off-white chassis
#define COL_SHELL_SILVER 0xBDF7  // Metallic silver bevels
#define COL_SHELL_SHADOW 0x7BCF  // Darker gray panel seams
#define COL_BEZEL_DARK   0x2124  // Gunmetal inner bezel & grilles
#define COL_SCREEN_BG    0x0083  // Deep midnight-blue glass
#define COL_GLASS_GLARE  0x1147  // Subtle screen reflection
#define COL_CYAN         0x07FF  // Primary neon cyan HUD
#define COL_CYAN_BRIGHT  0x87FF  // Ice-cyan core glow
#define COL_CYAN_DIM     0x03B1  // Subtle HUD lines & whiskers
#define COL_AMBER        0xFD20  // Side & neck indicator LEDs
#define COL_WHITE        0xFFFF  // Specular eye highlights

// Revert to confused state 3s after last packet
const unsigned long DATA_TIMEOUT_MS = 3000;

// Enter deep sleep AFK mode after 120 seconds of inactivity
const unsigned long AFK_IDLE_SEC = 120;

enum PetState {
  STATE_WAKE,
  STATE_NO_DATA,
  STATE_AFK,
  STATE_CHILL,
  STATE_WARMING,
  STATE_HEAVY,
  STATE_OVERHEAT,
  STATE_DATA_EAT
};

struct TelemetryData {
  float tempC = 0.0f;
  float netMbps = 0.0f;
  unsigned long idleSec = 0;
  unsigned long lastPacketMs = 0;
  
};