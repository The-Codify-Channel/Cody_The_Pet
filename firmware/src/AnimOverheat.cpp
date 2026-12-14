#include "Animations.h"
#include "CatRenderer.h"

#define COL_RED_ALERT   0xF800
#define COL_RED_DARK    0x4000
#define COL_FLAME_MID   0xFC00
#define COL_FLAME_CORE  0xFFE0

namespace {
  // Draw shocked panic eyes with trembling pupils
  void drawPanicEye(int cx, int cy, int jitterX, int jitterY, bool invertFlash) {
    uint16_t ringCol = invertFlash ? COL_WHITE : COL_RED_ALERT;
    uint16_t pupilCol = invertFlash ? COL_RED_ALERT : COL_WHITE;

    canvas.drawCircle(cx, cy, 11, ringCol);
    canvas.drawCircle(cx, cy, 10, COL_AMBER);
    canvas.fillCircle(cx, cy, 8, invertFlash ? COL_RED_DARK : COL_SCREEN_BG);

    // Tiny trembling pupil
    int px = cx + jitterX;
    int py = cy + jitterY;
    canvas.fillCircle(px, py, 3, pupilCol);
    canvas.drawPixel(px - 1, py - 1, COL_CYAN_BRIGHT);
  }

  // Draw screaming muzzle and maxed-out thermal warning bar
  void drawScreamMuzzle(int cx, int cy, int mouthR, bool invertFlash) {
    uint16_t hudCol = invertFlash ? COL_WHITE : COL_RED_ALERT;

    // Maxed-out blinking 5-bar thermal gauge at top-right
    canvas.fillRect(82, cy - 24, 18, 5, COL_BEZEL_DARK);
    canvas.drawRect(82, cy - 24, 18, 5, hudCol);
    for (int i = 0; i < 5; i++) {
      canvas.fillRect(84 + (i * 3), cy - 23, 2, 3, hudCol);
    }

    // Top-left warning exclamation mark
    canvas.fillRect(27, cy - 24, 2, 4, hudCol);
    canvas.drawPixel(27, cy - 18, hudCol);
    canvas.drawPixel(28, cy - 18, hudCol);

    // Glowing cyber-nose
    canvas.fillTriangle(cx - 4, cy + 3, cx + 4, cy + 3, cx, cy + 8, COL_AMBER);
    canvas.drawFastVLine(cx, cy + 8, 2, COL_AMBER);

    // Wide open screaming mouth
    canvas.fillCircle(cx, cy + 15, mouthR, COL_RED_ALERT);
    canvas.drawCircle(cx, cy + 15, mouthR, COL_WHITE);
    if (mouthR >= 5) {
      canvas.fillCircle(cx, cy + 16, mouthR - 3, COL_FLAME_CORE);
    }

    // Rigid shocked whiskers
    canvas.drawLine(cx - 15, cy + 8, 24, cy + 4, hudCol);
    canvas.drawLine(cx - 15, cy + 12, 23, cy + 12, COL_AMBER);
    canvas.drawLine(cx - 15, cy + 16, 25, cy + 20, hudCol);

    canvas.drawLine(cx + 15, cy + 8, 104, cy + 4, hudCol);
    canvas.drawLine(cx + 15, cy + 12, 105, cy + 12, COL_AMBER);
    canvas.drawLine(cx + 15, cy + 16, 103, cy + 20, hudCol);
  }

  // Draw animated pixel flames along bottom edge of screen
  void drawBottomFlames(unsigned long nowMs) {
    float t = nowMs * 0.015f;

    for (int x = 0; x < SCREEN_W; x += 4) {
      float wave1 = sin((x * 0.14f) + t);
      float wave2 = cos((x * 0.23f) - (t * 1.4f));
      int flameH = 12 + (int)((wave1 + wave2 + 2.0f) * 3.5f);
      int baseY = SCREEN_H - 1;

      // Outer red flame tongue
      canvas.fillTriangle(x - 2, baseY, x + 5, baseY, x + 1, baseY - flameH, COL_RED_ALERT);
      // Mid orange flame
      int midH = (flameH * 2) / 3;
      canvas.fillTriangle(x - 1, baseY, x + 4, baseY, x + 1, baseY - midH, COL_FLAME_MID);
      // Hot yellow core
      int coreH = flameH / 3;
      canvas.fillRect(x, baseY - coreH, 3, coreH, COL_FLAME_CORE);
    }

    // Rising embers
    for (int i = 0; i < 4; i++) {
      unsigned long cycle = (nowMs + (i * 230)) % 900;
      float p = cycle / 900.0f;
      int ex = 18 + (i * 30) + (int)(sin(p * 6.0f + i) * 4.0f);
      int ey = 142 - (int)(p * 26.0f);
      canvas.fillRect(ex, ey, 2, 2, (i % 2 == 0) ? COL_FLAME_CORE : COL_RED_ALERT);
    }
  }
}

namespace Animations {

void renderOverheat(unsigned long nowMs, float tempC) {
  // Periodic color-inversion strobe flash
  bool invertFlash = ((nowMs / 160) % 4 == 0);
  canvas.fillScreen(invertFlash ? COL_RED_DARK : COL_BG);

  // Rapid panic tremor
  int shakeX = ((nowMs / 35) % 2 == 0) ? -2 : 2;
  int shakeY = ((nowMs / 50) % 2 == 0) ? -1 : 1;
  int bobY = -3 + shakeY;

  CatRenderer::drawChassis(bobY, 7, 3, true);
  CatRenderer::drawBezelEcg(bobY, 3, nowMs);

  // Red/white flashing siren bar on forehead
  int topY = 32 + bobY;
  uint16_t sirenCol = invertFlash ? COL_WHITE : COL_RED_ALERT;
  canvas.fillRect(49, topY + 3, 30, 3, sirenCol);

  // Invert visor interior on strobe frames
  if (invertFlash) {
    canvas.fillRoundRect(21, topY + 15, 86, 62, 8, COL_RED_DARK);
    canvas.drawRoundRect(17, topY + 11, 94, 70, 11, COL_WHITE);
  }

  int faceCx = 64 + shakeX;
  int faceCy = 78 + bobY;

  // Oscillating screaming mouth radius
  int mouthR = 5 + ((nowMs / 90) % 3);
  drawScreamMuzzle(faceCx, faceCy, mouthR, invertFlash);

  // Trembling panic eyes
  int pupilJitterX = ((nowMs / 30) % 3) - 1;
  int pupilJitterY = ((nowMs / 45) % 3) - 1;
  drawPanicEye(45 + shakeX, faceCy - 7, pupilJitterX, pupilJitterY, invertFlash);
  drawPanicEye(83 + shakeX, faceCy - 7, -pupilJitterX, pupilJitterY, invertFlash);

  // Blazing flames at the bottom of the screen
  drawBottomFlames(nowMs);
}

} // namespace Animations