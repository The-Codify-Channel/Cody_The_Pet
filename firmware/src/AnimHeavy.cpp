#include "Animations.h"
#include "CatRenderer.h"

namespace {
  void drawStrainMark(int cx, int cy, bool pulse) {
    uint16_t col = pulse ? COL_AMBER : COL_CYAN_BRIGHT;
    canvas.drawLine(cx - 4, cy - 1, cx - 1, cy - 1, col);
    canvas.drawLine(cx - 1, cy - 1, cx - 1, cy - 4, col);

    canvas.drawLine(cx + 4, cy - 1, cx + 1, cy - 1, col);
    canvas.drawLine(cx + 1, cy - 1, cx + 1, cy - 4, col);

    canvas.drawLine(cx - 4, cy + 2, cx - 1, cy + 2, col);
    canvas.drawLine(cx - 1, cy + 2, cx - 1, cy + 5, col);

    canvas.drawLine(cx + 4, cy + 2, cx + 1, cy + 2, col);
    canvas.drawLine(cx + 1, cy + 2, cx + 1, cy + 5, col);
  }

  void drawFlyingSweat(int topY, unsigned long nowMs) {
    unsigned long cycle = nowMs % 900;
    float t = cycle / 900.0f;

    int dx = (int)(t * 11.0f);
    int dy = (int)(-sin(t * PI) * 8.0f + (t * 6.0f));

    int lx = 10 - dx;
    int ly = topY + 14 + dy;
    if (lx > 1) {
      canvas.fillCircle(lx, ly, 2, COL_CYAN_BRIGHT);
      canvas.drawPixel(lx + 2, ly - 1, COL_CYAN);
    }

    int rx = 118 + dx;
    int ry = topY + 14 + dy;
    if (rx < SCREEN_W - 1) {
      canvas.fillCircle(rx, ry, 2, COL_CYAN_BRIGHT);
      canvas.drawPixel(rx - 2, ry - 1, COL_CYAN);
    }
  }

  void drawWeightLifting(int liftOffset, bool strainPulse) {
    int barY = 145 - liftOffset;
    uint16_t plateCol = strainPulse ? COL_AMBER : COL_CYAN_BRIGHT;

    canvas.fillRect(14, barY - 2, 100, 4, COL_SHELL_SILVER);
    canvas.drawFastHLine(14, barY - 2, 100, COL_WHITE);

    canvas.fillRoundRect(8, barY - 11, 6, 22, 2, COL_BEZEL_DARK);
    canvas.drawRoundRect(8, barY - 11, 6, 22, 2, plateCol);
    canvas.fillRoundRect(15, barY - 8, 5, 16, 1, COL_SHELL_WHITE);

    canvas.fillRoundRect(114, barY - 11, 6, 22, 2, COL_BEZEL_DARK);
    canvas.drawRoundRect(114, barY - 11, 6, 22, 2, plateCol);
    canvas.fillRoundRect(108, barY - 8, 5, 16, 1, COL_SHELL_WHITE);

    int lPawX = 34;
    canvas.fillRoundRect(lPawX - 9, barY - 7, 18, 16, 6, COL_SHELL_WHITE);
    canvas.drawRoundRect(lPawX - 9, barY - 7, 18, 16, 6, COL_SHELL_SHADOW);
    canvas.fillRect(lPawX - 5, barY - 3, 10, 3, COL_CYAN);

    int rPawX = 94;
    canvas.fillRoundRect(rPawX - 9, barY - 7, 18, 16, 6, COL_SHELL_WHITE);
    canvas.drawRoundRect(rPawX - 9, barY - 7, 18, 16, 6, COL_SHELL_SHADOW);
    canvas.fillRect(rPawX - 5, barY - 3, 10, 3, COL_CYAN);
  }
}

namespace Animations {

void renderHeavy(unsigned long nowMs, float tempC) {
  canvas.fillScreen(COL_BG);

  float liftWave = (sin(nowMs * 0.004f) + 1.0f) * 0.5f;
  int liftOffset = (int)(liftWave * 9.0f);

  int shakeX = (liftWave > 0.65f) ? (((nowMs / 40) % 2 == 0) ? -1 : 1) : 0;
  int bobY = -2 - (liftOffset / 3);
  int earSquash = 4 + (int)(liftWave * 4.0f);
  bool strainPulse = ((nowMs / 180) % 2 == 0);

  CatRenderer::drawChassis(bobY, earSquash, 3, strainPulse);
  CatRenderer::drawBezelEcg(bobY, 3, nowMs);

  int topY = 32 + bobY;
  canvas.fillRect(49, topY + 3, 30, 3, strainPulse ? COL_AMBER : COL_CYAN_BRIGHT);

  float pantWave = (sin(nowMs * 0.016f) + 1.0f) * 0.5f;
  int mouthR = 3 + (int)(pantWave * 3.0f);

  int faceCx = 64 + shakeX;
  int faceCy = 78 + bobY;

  CatRenderer::drawMuzzleAndWhiskers(faceCx, faceCy, true, mouthR);

  // Scale 5-bar thermal gauge across 71C - 89C range
  int loadBars = constrain((int)((tempC - 71.0f) / 3.8f) + 1, 1, 5);
  canvas.fillRect(82, faceCy - 24, 18, 5, COL_BEZEL_DARK);
  canvas.drawRect(82, faceCy - 24, 18, 5, COL_AMBER);
  for (int i = 0; i < loadBars; i++) {
    uint16_t segCol = (i == 4 && strainPulse) ? COL_WHITE : COL_AMBER;
    canvas.fillRect(84 + (i * 3), faceCy - 23, 2, 3, segCol);
  }

  drawStrainMark(33 + shakeX, faceCy - 18, strainPulse);
  CatRenderer::drawSquintEye(45 + shakeX, faceCy - 7, true);
  CatRenderer::drawSquintEye(83 + shakeX, faceCy - 7, false);

  drawFlyingSweat(topY, nowMs);
  drawWeightLifting(liftOffset, strainPulse);
}

} // namespace Animations