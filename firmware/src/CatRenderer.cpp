#include "CatRenderer.h"

GFXcanvas16 canvas(SCREEN_W, SCREEN_H);

namespace CatRenderer {

void drawChassis(int yOffset, int earSquash, int batteryBars, bool pulseActive) {
  int topY = 32 + yOffset;
  uint16_t ledCol = pulseActive ? COL_CYAN_BRIGHT : COL_CYAN;

  // Side antenna stubs
  canvas.fillRect(6, topY + 10, 3, 14, COL_SHELL_SHADOW);
  canvas.fillRect(119, topY + 10, 3, 14, COL_SHELL_SHADOW);
  canvas.fillCircle(7, topY + 9, 2, COL_BEZEL_DARK);
  canvas.fillCircle(120, topY + 9, 2, COL_BEZEL_DARK);

  // Left mecha ear
  int lEarTipY = topY - 18 + earSquash;
  canvas.fillTriangle(16, topY + 4, 20, lEarTipY, 46, topY + 2, COL_SHELL_WHITE);
  canvas.drawTriangle(16, topY + 4, 20, lEarTipY, 46, topY + 2, COL_SHELL_SHADOW);
  canvas.fillTriangle(21, topY + 2, 23, lEarTipY + 5, 41, topY + 1, COL_BEZEL_DARK);
  canvas.drawLine(22, lEarTipY + 6, 37, topY - 1, ledCol);

  // Right mecha ear
  int rEarTipY = topY - 18 + earSquash;
  canvas.fillTriangle(112, topY + 4, 108, rEarTipY, 82, topY + 2, COL_SHELL_WHITE);
  canvas.drawTriangle(112, topY + 4, 108, rEarTipY, 82, topY + 2, COL_SHELL_SHADOW);
  canvas.fillTriangle(107, topY + 2, 105, rEarTipY + 5, 87, topY + 1, COL_BEZEL_DARK);
  canvas.drawLine(106, rEarTipY + 6, 91, topY - 1, ledCol);

  // Side speaker pods with amber LEDs
  canvas.fillRoundRect(5, topY + 26, 6, 36, 3, COL_SHELL_SILVER);
  canvas.fillRect(6, topY + 32, 3, 24, COL_BEZEL_DARK);
  canvas.drawPixel(7, topY + 44, COL_AMBER);

  canvas.fillRoundRect(117, topY + 26, 6, 36, 3, COL_SHELL_SILVER);
  canvas.fillRect(119, topY + 32, 3, 24, COL_BEZEL_DARK);
  canvas.drawPixel(120, topY + 44, COL_AMBER);

  // Main white monitor body
  canvas.fillRoundRect(10, topY, 108, 92, 15, COL_SHELL_WHITE);
  canvas.drawRoundRect(10, topY, 108, 92, 15, COL_SHELL_SILVER);
  canvas.drawRoundRect(11, topY + 1, 106, 90, 14, COL_SHELL_SHADOW);

  // Top center forehead LED bar
  canvas.fillRect(46, topY + 2, 36, 5, COL_BEZEL_DARK);
  canvas.fillRect(49, topY + 3, 30, 3, ledCol);

  // Corner screw details
  canvas.drawPixel(16, topY + 6, COL_SHELL_SHADOW);
  canvas.drawPixel(111, topY + 6, COL_SHELL_SHADOW);
  canvas.drawPixel(16, topY + 85, COL_SHELL_SHADOW);
  canvas.drawPixel(111, topY + 85, COL_SHELL_SHADOW);

  // Symmetrical bottom bezel details + center ECG window
  canvas.fillCircle(35, topY + 86, 2, COL_BEZEL_DARK);
  canvas.fillRoundRect(46, topY + 83, 36, 7, 2, COL_BEZEL_DARK);
  canvas.fillRoundRect(86, topY + 85, 9, 3, 1, COL_BEZEL_DARK);
  canvas.fillCircle(99, topY + 86, 1, COL_CYAN);

  // Gunmetal inner screen bezel
  canvas.fillRoundRect(17, topY + 11, 94, 70, 11, COL_BEZEL_DARK);
  canvas.drawRoundRect(17, topY + 11, 94, 70, 11, COL_SHELL_SHADOW);

  // Deep dark glass screen
  canvas.fillRoundRect(21, topY + 15, 86, 62, 8, COL_SCREEN_BG);

  // Subtle top-left glass reflection
  canvas.fillTriangle(24, topY + 17, 56, topY + 17, 24, topY + 33, COL_GLASS_GLARE);

  // Bottom mechanical neck collar
  int neckY = topY + 93;
  canvas.fillRoundRect(38, neckY, 52, 12, 4, COL_SHELL_SILVER);
  canvas.drawRoundRect(38, neckY, 52, 12, 4, COL_SHELL_SHADOW);
  canvas.fillRect(42, neckY + 3, 18, 6, COL_BEZEL_DARK);

  // 3 glowing cyan battery bars on neck
  for (int i = 0; i < 3; i++) {
    uint16_t barCol = (i < batteryBars) ? COL_CYAN_BRIGHT : COL_SHELL_SHADOW;
    canvas.fillRect(44 + (i * 5), neckY + 4, 3, 4, barCol);
  }
  canvas.fillRect(78, neckY + 4, 2, 4, COL_AMBER);
}

void drawBezelEcg(int yOffset, int mode, unsigned long nowMs) {
  int midY = 32 + yOffset + 86;
  int startX = 48;
  int width = 32;

  if (mode == 0) {
    // Flatline when no telemetry data
    canvas.drawFastHLine(startX, midY, width - 2, COL_CYAN_DIM);
    if ((nowMs / 350) % 2 == 0) {
      canvas.drawPixel(startX + width - 1, midY, COL_AMBER);
    }
    return;
  }

  int speedDiv = (mode == 1) ? 35 : ((mode == 2) ? 22 : 14);
  uint16_t peakCol = (mode == 3) ? COL_AMBER : COL_CYAN_BRIGHT;

  canvas.drawFastHLine(startX, midY, width, COL_CYAN_DIM);

  int phase = (nowMs / speedDiv) % width;
  int px = startX + phase;
  if (phase > 2 && phase < width - 3) {
    canvas.drawLine(px - 2, midY, px, midY - 2, peakCol);
    canvas.drawLine(px, midY - 2, px + 2, midY + 2, COL_CYAN_BRIGHT);
    canvas.drawLine(px + 2, midY + 2, px + 3, midY, COL_CYAN);
  }
}

void drawMuzzleAndWhiskers(int cx, int cy, bool openMouth, int mouthRadius) {
  // Micro HUD brackets inside visor
  canvas.drawFastHLine(25, cy - 24, 8, COL_CYAN_DIM);
  canvas.drawFastVLine(25, cy - 24, 5, COL_CYAN_DIM);
  canvas.drawFastHLine(95, cy - 24, 8, COL_CYAN_DIM);
  canvas.drawFastVLine(102, cy - 24, 5, COL_CYAN_DIM);

  // Glowing triangular cyber-nose
  canvas.fillTriangle(cx - 4, cy + 4, cx + 4, cy + 4, cx, cy + 9, COL_CYAN);
  canvas.drawFastHLine(cx - 2, cy + 5, 5, COL_CYAN_BRIGHT);

  // Vertical philtrum line
  canvas.drawFastVLine(cx, cy + 9, 4, COL_CYAN);

  if (openMouth) {
    canvas.fillCircle(cx, cy + 15, mouthRadius, COL_CYAN_DIM);
    canvas.drawCircle(cx, cy + 15, mouthRadius, COL_CYAN_BRIGHT);
  } else {
    canvas.drawCircleHelper(cx - 4, cy + 12, 4, 4, COL_CYAN);
    canvas.drawCircleHelper(cx - 4, cy + 12, 4, 8, COL_CYAN);
    canvas.drawCircleHelper(cx + 4, cy + 12, 4, 4, COL_CYAN);
    canvas.drawCircleHelper(cx + 4, cy + 12, 4, 8, COL_CYAN);
  }

  // Cheek sensor dots
  canvas.drawPixel(cx - 11, cy + 10, COL_CYAN_BRIGHT);
  canvas.drawPixel(cx - 11, cy + 13, COL_CYAN);
  canvas.drawPixel(cx + 11, cy + 10, COL_CYAN_BRIGHT);
  canvas.drawPixel(cx + 11, cy + 13, COL_CYAN);

  // 3 sleek whiskers per side
  canvas.drawLine(cx - 15, cy + 9, 24, cy + 6, COL_CYAN);
  canvas.drawLine(cx - 15, cy + 12, 23, cy + 12, COL_CYAN_DIM);
  canvas.drawLine(cx - 15, cy + 15, 25, cy + 18, COL_CYAN);

  canvas.drawLine(cx + 15, cy + 9, 104, cy + 6, COL_CYAN);
  canvas.drawLine(cx + 15, cy + 12, 105, cy + 12, COL_CYAN_DIM);
  canvas.drawLine(cx + 15, cy + 15, 103, cy + 18, COL_CYAN);
}

void drawHudEye(int cx, int cy, int lookX, int lookY, float openness) {
  int rOuter = 11;
  int halfH = (int)(rOuter * openness);

  if (halfH <= 2) {
    canvas.fillRoundRect(cx - 11, cy - 1, 22, 3, 1, COL_CYAN_BRIGHT);
    return;
  }

  canvas.drawCircle(cx, cy, rOuter, COL_CYAN_BRIGHT);
  canvas.drawCircle(cx, cy, rOuter - 1, COL_CYAN);

  canvas.drawFastHLine(cx - rOuter - 2, cy, 3, COL_CYAN);
  canvas.drawFastHLine(cx + rOuter, cy, 3, COL_CYAN);
  canvas.drawFastVLine(cx, cy - rOuter - 2, 3, COL_CYAN);

  int px = cx + lookX;
  int py = cy + lookY;
  canvas.fillCircle(px, py, 5, COL_SCREEN_BG);
  canvas.drawCircle(px, py, 6, COL_CYAN_DIM);

  canvas.fillCircle(px - 3, py - 3, 2, COL_WHITE);
  canvas.drawPixel(px + 3, py + 2, COL_CYAN_BRIGHT);

  int lidCut = rOuter - halfH;
  if (lidCut > 0) {
    canvas.fillRect(cx - rOuter - 2, cy - rOuter - 2, (rOuter + 2) * 2, lidCut, COL_SCREEN_BG);
    canvas.fillRect(cx - rOuter - 2, cy + halfH + 1, (rOuter + 2) * 2, lidCut, COL_SCREEN_BG);
    canvas.drawFastHLine(cx - 10, cy - halfH, 20, COL_CYAN_BRIGHT);
  }
}

void drawHappyEye(int cx, int cy) {
  for (int t = 0; t < 3; t++) {
    canvas.drawLine(cx - 10, cy + 3 - t, cx, cy - 6 - t, COL_CYAN_BRIGHT);
    canvas.drawLine(cx, cy - 6 - t, cx + 10, cy + 3 - t, COL_CYAN_BRIGHT);
  }
  canvas.drawFastHLine(cx - 8, cy + 6, 16, COL_CYAN_DIM);
}

void drawSquintEye(int cx, int cy, bool isLeft) {
  if (isLeft) {
    canvas.drawLine(cx - 9, cy - 6, cx + 6, cy, COL_CYAN_BRIGHT);
    canvas.drawLine(cx + 6, cy, cx - 9, cy + 6, COL_CYAN_BRIGHT);
    canvas.drawLine(cx - 9, cy - 5, cx + 5, cy, COL_CYAN);
    canvas.drawLine(cx + 5, cy, cx - 9, cy + 5, COL_CYAN);
  } else {
    canvas.drawLine(cx + 9, cy - 6, cx - 6, cy, COL_CYAN_BRIGHT);
    canvas.drawLine(cx - 6, cy, cx + 9, cy + 6, COL_CYAN_BRIGHT);
    canvas.drawLine(cx + 9, cy - 5, cx - 5, cy, COL_CYAN);
    canvas.drawLine(cx - 5, cy, cx + 9, cy + 5, COL_CYAN);
  }
}

} // namespace CatRenderer