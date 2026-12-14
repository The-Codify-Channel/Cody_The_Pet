#include "Animations.h"
#include "CatRenderer.h"

namespace {
  void drawFocusedMuzzle(int cx, int cy, float tempC) {
    // Top-right mini thermal bar inside visor
    int loadLevel = constrain((int)((tempC - 50.0f) / 4.0f) + 1, 1, 5);
    canvas.drawRect(82, cy - 24, 18, 5, COL_CYAN_DIM);
    for (int i = 0; i < loadLevel; i++) {
      uint16_t barCol = (i >= 3) ? COL_AMBER : COL_CYAN_BRIGHT;
      canvas.fillRect(84 + (i * 3), cy - 23, 2, 3, barCol);
    }

    // Top-left HUD corner bracket
    canvas.drawFastHLine(25, cy - 24, 8, COL_CYAN_DIM);
    canvas.drawFastVLine(25, cy - 24, 5, COL_CYAN_DIM);

    // Glowing triangular cyber-nose
    canvas.fillTriangle(cx - 4, cy + 4, cx + 4, cy + 4, cx, cy + 9, COL_CYAN);
    canvas.drawFastHLine(cx - 2, cy + 5, 5, COL_CYAN_BRIGHT);
    canvas.drawFastVLine(cx, cy + 9, 3, COL_CYAN);

    // Focused determined mouth
    canvas.drawLine(cx - 7, cy + 13, cx - 2, cy + 12, COL_CYAN_BRIGHT);
    canvas.drawFastHLine(cx - 2, cy + 12, 5, COL_CYAN_BRIGHT);
    canvas.drawLine(cx + 3, cy + 12, cx + 7, cy + 14, COL_CYAN_BRIGHT);

    // Cheek sensor dots
    canvas.drawPixel(cx - 11, cy + 10, COL_AMBER);
    canvas.drawPixel(cx - 11, cy + 13, COL_CYAN);
    canvas.drawPixel(cx + 11, cy + 10, COL_AMBER);
    canvas.drawPixel(cx + 11, cy + 13, COL_CYAN);

    // Taut cyber whiskers
    canvas.drawLine(cx - 15, cy + 9, 24, cy + 7, COL_CYAN_BRIGHT);
    canvas.drawLine(cx - 15, cy + 12, 23, cy + 12, COL_CYAN);
    canvas.drawLine(cx - 15, cy + 15, 25, cy + 17, COL_CYAN_DIM);

    canvas.drawLine(cx + 15, cy + 9, 104, cy + 7, COL_CYAN_BRIGHT);
    canvas.drawLine(cx + 15, cy + 12, 105, cy + 12, COL_CYAN);
    canvas.drawLine(cx + 15, cy + 15, 103, cy + 17, COL_CYAN_DIM);
  }

  void drawSweatDrop(int x, int startY, unsigned long nowMs) {
    unsigned long cycle = nowMs % 2400;
    if (cycle > 2000) return;

    float progress = cycle / 2000.0f;
    int dy = startY + (int)(progress * 14.0f);

    canvas.fillCircle(x, dy + 3, 2, COL_CYAN);
    canvas.fillTriangle(x - 2, dy + 3, x + 2, dy + 3, x, dy - 2, COL_CYAN_BRIGHT);
    canvas.drawPixel(x - 1, dy + 2, COL_WHITE);
  }
}

namespace Animations {

void renderWarming(unsigned long nowMs, float tempC) {
  canvas.fillScreen(COL_BG);

  int bobY = 2 + (int)(sin(nowMs * 0.008f) * 1.5f);
  bool pulse = ((nowMs / 350) % 2 == 0);

  CatRenderer::drawChassis(bobY, 1, 3, pulse);
  CatRenderer::drawBezelEcg(bobY, (tempC > 60.0f) ? 3 : 2, nowMs);

  int topY = 32 + bobY;
  canvas.fillRect(49, topY + 3, 30, 3, pulse ? COL_AMBER : COL_CYAN_BRIGHT);

  int faceCy = 78 + bobY;
  drawFocusedMuzzle(64, faceCy, tempC);

  int lookX = (int)(sin(nowMs * 0.004f) * 2.0f);

  CatRenderer::drawHudEye(45, faceCy - 7, lookX, 0, 0.68f);
  CatRenderer::drawHudEye(83, faceCy - 7, lookX, 0, 0.68f);

  canvas.drawLine(34, faceCy - 18, 54, faceCy - 13, COL_CYAN_BRIGHT);
  canvas.drawLine(34, faceCy - 17, 54, faceCy - 12, COL_AMBER);

  canvas.drawLine(94, faceCy - 18, 74, faceCy - 13, COL_CYAN_BRIGHT);
  canvas.drawLine(94, faceCy - 17, 74, faceCy - 12, COL_AMBER);

  drawSweatDrop(99, faceCy - 15, nowMs);
}

} // namespace Animations