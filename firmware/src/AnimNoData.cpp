#include "Animations.h"
#include "CatRenderer.h"

namespace {
  void drawConfusedMuzzle(int cx, int cy, unsigned long nowMs) {
    // Corner HUD brackets
    canvas.drawFastHLine(25, cy - 24, 8, COL_CYAN_DIM);
    canvas.drawFastVLine(25, cy - 24, 5, COL_CYAN_DIM);
    canvas.drawFastHLine(95, cy - 24, 8, COL_CYAN_DIM);
    canvas.drawFastVLine(102, cy - 24, 5, COL_CYAN_DIM);

    // Glowing triangular cyber-nose
    canvas.fillTriangle(cx - 4, cy + 4, cx + 4, cy + 4, cx, cy + 9, COL_CYAN);
    canvas.drawFastHLine(cx - 2, cy + 5, 5, COL_CYAN_BRIGHT);
    canvas.drawFastVLine(cx, cy + 9, 3, COL_CYAN);

    // Animated wavy confused mouth
    float phase = nowMs * 0.008f;
    for (int x = -11; x <= 11; x++) {
      int wy = cy + 14 + (int)(sin((x * 0.45f) + phase) * 2.0f);
      canvas.drawPixel(cx + x, wy, COL_CYAN_BRIGHT);
      canvas.drawPixel(cx + x, wy + 1, COL_CYAN);
    }

    // Cheek sensor dots
    canvas.drawPixel(cx - 11, cy + 10, COL_CYAN_BRIGHT);
    canvas.drawPixel(cx - 11, cy + 13, COL_CYAN_DIM);
    canvas.drawPixel(cx + 11, cy + 10, COL_CYAN_BRIGHT);
    canvas.drawPixel(cx + 11, cy + 13, COL_CYAN_DIM);

    // Sleek cyber whiskers
    canvas.drawLine(cx - 15, cy + 9, 24, cy + 8, COL_CYAN);
    canvas.drawLine(cx - 15, cy + 12, 23, cy + 14, COL_CYAN_DIM);
    canvas.drawLine(cx - 15, cy + 15, 25, cy + 20, COL_CYAN);

    canvas.drawLine(cx + 15, cy + 9, 104, cy + 7, COL_CYAN);
    canvas.drawLine(cx + 15, cy + 12, 105, cy + 13, COL_CYAN_DIM);
    canvas.drawLine(cx + 15, cy + 15, 103, cy + 19, COL_CYAN);
  }
}

namespace Animations {

void renderNoData(unsigned long nowMs) {
  canvas.fillScreen(COL_BG);

  int bobY = 15 + (int)(sin(nowMs * 0.0035f) * 2.0f);
  int twitchCycle = nowMs % 4000;
  int earSquash = (twitchCycle > 3600 && twitchCycle < 3850) ? 4 : 0;
  bool colorToggle = ((nowMs / 450) % 2 == 0);

  CatRenderer::drawChassis(bobY, earSquash, colorToggle ? 1 : 0, false);
  CatRenderer::drawBezelEcg(bobY, 0, nowMs);

  // Forehead signal scanner bar
  int topY = 32 + bobY;
  canvas.fillRect(49, topY + 3, 30, 3, COL_BEZEL_DARK);
  int scanX = 50 + (int)((sin(nowMs * 0.007f) + 1.0f) * 11.0f);
  canvas.fillRect(scanX, topY + 3, 7, 3, COL_AMBER);

  // Floating question mark overhead
  int qY = 4 + (int)(sin(nowMs * 0.006f) * 3.0f);
  uint16_t qCol = colorToggle ? COL_AMBER : COL_CYAN_BRIGHT;
  canvas.setTextSize(3);
  canvas.setTextColor(qCol);
  canvas.setCursor(56, qY);
  canvas.print("?");

  int faceCy = 78 + bobY;
  drawConfusedMuzzle(64, faceCy, nowMs);

  CatRenderer::drawHudEye(45, faceCy - 8, 0, 0, 1.0f);
  canvas.drawLine(35, faceCy - 21, 45, faceCy - 23, COL_CYAN_BRIGHT);
  canvas.drawLine(45, faceCy - 23, 54, faceCy - 20, COL_CYAN_BRIGHT);

  CatRenderer::drawHudEye(83, faceCy - 8, 0, 0, 0.0f);
  canvas.drawLine(73, faceCy - 18, 93, faceCy - 15, COL_CYAN_BRIGHT);
  canvas.drawLine(73, faceCy - 17, 93, faceCy - 14, COL_CYAN);

  // Periodic thinking mecha-paw rising on bottom-left
  unsigned long pawCycle = nowMs % 5200;
  if (pawCycle > 1800 && pawCycle < 4400) {
    float pNorm = (pawCycle - 1800) / 2600.0f;
    float rise = sin(pNorm * PI);
    int tap = (int)(sin(nowMs * 0.018f) * 2.0f);
    int pawX = 28;
    int pawY = 162 - (int)(rise * 26.0f) + tap;

    canvas.fillRoundRect(pawX - 11, pawY - 12, 22, 26, 8, COL_SHELL_WHITE);
    canvas.drawRoundRect(pawX - 11, pawY - 12, 22, 26, 8, COL_SHELL_SHADOW);
    canvas.fillCircle(pawX, pawY + 2, 4, COL_CYAN);
    canvas.fillCircle(pawX - 5, pawY - 5, 2, COL_CYAN_BRIGHT);
    canvas.fillCircle(pawX, pawY - 7, 2, COL_CYAN_BRIGHT);
    canvas.fillCircle(pawX + 5, pawY - 5, 2, COL_CYAN_BRIGHT);
  }
}

} // namespace Animations