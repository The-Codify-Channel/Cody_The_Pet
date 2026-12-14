#include "Animations.h"
#include "CatRenderer.h"

#define COL_BLUSH_BASE   0x7804
#define COL_BLUSH_STRIPE 0xF988

namespace {
  // Draw bold glowing closed sleeping eyes
  void drawSleepEye(int cx, int cy, bool isLeft) {
    // Soft outer glow arc
    for (int dx = -8; dx <= 8; dx++) {
      int dy = (int)(cos((dx / 8.0f) * (PI * 0.5f)) * 5.0f);
      canvas.drawPixel(cx + dx, cy + dy - 1, COL_CYAN_DIM);
      canvas.drawPixel(cx + dx, cy + dy + 2, COL_CYAN_DIM);
    }

    // Thick bright main eyelid curve
    for (int dx = -8; dx <= 8; dx++) {
      int dy = (int)(cos((dx / 8.0f) * (PI * 0.5f)) * 5.0f);
      canvas.drawPixel(cx + dx, cy + dy, COL_CYAN_BRIGHT);
      canvas.drawPixel(cx + dx, cy + dy + 1, COL_CYAN_BRIGHT);
    }

    // Subtle outer eyelash ticks
    if (isLeft) {
      canvas.drawLine(cx - 8, cy, cx - 10, cy - 2, COL_CYAN);
      canvas.drawLine(cx - 7, cy + 2, cx - 9, cy + 1, COL_CYAN_DIM);
    } else {
      canvas.drawLine(cx + 8, cy, cx + 10, cy - 2, COL_CYAN);
      canvas.drawLine(cx + 7, cy + 2, cx + 9, cy + 1, COL_CYAN_DIM);
    }
  }

  // Draw anime-style cheek blush with diagonal hatch lines
  void drawAnimeBlush(int cx, int cy) {
    // Soft crimson oval base
    canvas.fillRoundRect(cx - 6, cy - 2, 12, 5, 2, COL_BLUSH_BASE);

    // Three diagonal anime blush stripes
    canvas.drawLine(cx - 4, cy + 2, cx - 2, cy - 2, COL_BLUSH_STRIPE);
    canvas.drawLine(cx - 1, cy + 2, cx + 1, cy - 2, COL_BLUSH_STRIPE);
    canvas.drawLine(cx + 2, cy + 2, cx + 4, cy - 2, COL_BLUSH_STRIPE);
  }

  // Draw relaxed sleeping muzzle with expanding sleep bubble
  void drawSleepMuzzle(int cx, int cy, float breathWave) {
    // Corner HUD brackets
    canvas.drawFastHLine(25, cy - 24, 8, COL_CYAN_DIM);
    canvas.drawFastVLine(25, cy - 24, 5, COL_CYAN_DIM);
    canvas.drawFastHLine(95, cy - 24, 8, COL_CYAN_DIM);
    canvas.drawFastVLine(102, cy - 24, 5, COL_CYAN_DIM);

    // Dim triangular cyber-nose
    canvas.fillTriangle(cx - 4, cy + 4, cx + 4, cy + 4, cx, cy + 9, COL_CYAN_DIM);
    canvas.drawFastVLine(cx, cy + 9, 3, COL_CYAN_DIM);

    // Relaxed tiny cat mouth
    canvas.drawCircleHelper(cx - 3, cy + 12, 3, 4, COL_CYAN_DIM);
    canvas.drawCircleHelper(cx + 3, cy + 12, 3, 8, COL_CYAN_DIM);

    // Drooping relaxed whiskers
    canvas.drawLine(cx - 15, cy + 10, 24, cy + 10, COL_CYAN_DIM);
    canvas.drawLine(cx - 15, cy + 13, 24, cy + 16, COL_CYAN_DIM);

    canvas.drawLine(cx + 15, cy + 10, 104, cy + 10, COL_CYAN_DIM);
    canvas.drawLine(cx + 15, cy + 13, 104, cy + 16, COL_CYAN_DIM);

    // Expanding sleep bubble near nose
    int bubbleR = 3 + (int)(breathWave * 4.5f);
    int bx = cx + 6 + (bubbleR / 2);
    int by = cy + 6 - (bubbleR / 2);
    canvas.drawCircle(bx, by, bubbleR, COL_CYAN);
    if (bubbleR >= 5) {
      canvas.drawPixel(bx - 2, by - 2, COL_CYAN_BRIGHT);
    }
  }

  // Draw floating Z-z-z particles rising diagonally
  void drawFloatingZzz(unsigned long nowMs) {
    for (int i = 0; i < 3; i++) {
      unsigned long cycle = (nowMs + (i * 1100)) % 3300;
      float p = cycle / 3300.0f;

      int zx = 86 + (int)(p * 24.0f) + (int)(sin(p * 6.0f + i) * 3.0f);
      int zy = 34 - (int)(p * 28.0f);

      if (zy < 2 || zx > 118) continue;

      uint8_t txtSize = (p > 0.55f) ? 2 : 1;
      uint16_t zCol = (p > 0.75f) ? COL_CYAN_DIM : ((txtSize == 2) ? COL_CYAN_BRIGHT : COL_CYAN);

      canvas.setTextSize(txtSize);
      canvas.setTextColor(zCol);
      canvas.setCursor(zx, zy);
      canvas.print("Z");
    }
  }
}

namespace Animations {

void renderAfk(unsigned long nowMs) {
  canvas.fillScreen(COL_BG);

  // Slow deep breathing cycle
  float breathWave = (sin(nowMs * 0.0015f) + 1.0f) * 0.5f;
  int bobY = 10 + (int)(breathWave * 3.0f);
  int earSquash = 7 + (int)(breathWave * 2.0f);

  // Low-power standby chassis
  CatRenderer::drawChassis(bobY, earSquash, 1, false);
  CatRenderer::drawBezelEcg(bobY, 0, nowMs);

  // Dim forehead standby indicator
  int topY = 32 + bobY;
  canvas.fillRect(49, topY + 3, 30, 3, COL_CYAN_DIM);

  int faceCy = 78 + bobY;
  drawSleepMuzzle(64, faceCy, breathWave);
  drawAnimeBlush(35, faceCy + 2);
  drawAnimeBlush(93, faceCy + 2);
  drawSleepEye(45, faceCy - 8, true);
  drawSleepEye(83, faceCy - 8, false);

  drawFloatingZzz(nowMs);
}

} // namespace Animations