#include "Animations.h"
#include "CatRenderer.h"

namespace {
  float curLookX = 0.0f;
  float curLookY = 0.0f;
  int targetLookX = 0;
  int targetLookY = 0;
  unsigned long nextLookChangeMs = 0;

  unsigned long nextBlinkMs = 2500;
  unsigned long blinkStartMs = 0;
  bool isBlinking = false;
  bool doDoubleBlink = false;

  unsigned long nextHappyMs = 8000;
  unsigned long happyUntilMs = 0;

  void drawPurrSparkles(int cy, unsigned long nowMs) {
    int offset = (int)(sin(nowMs * 0.01f) * 2.0f);
    canvas.drawFastHLine(27, cy - 19 + offset, 5, COL_CYAN_BRIGHT);
    canvas.drawFastVLine(29, cy - 21 + offset, 5, COL_CYAN_BRIGHT);
    canvas.drawFastHLine(96, cy - 17 - offset, 5, COL_CYAN);
    canvas.drawFastVLine(98, cy - 19 - offset, 5, COL_CYAN);
  }
}

namespace Animations {

void renderChill(unsigned long nowMs) {
  canvas.fillScreen(COL_BG);

  bool isHappy = (nowMs < happyUntilMs);
  if (!isHappy && nowMs >= nextHappyMs) {
    happyUntilMs = nowMs + 1600;
    nextHappyMs = nowMs + random(9000, 15000);
    isHappy = true;
  }

  int bobY = (int)(sin(nowMs * 0.0028f) * 2.0f);
  if (isHappy) {
    bobY += ((nowMs / 60) % 2 == 0) ? 0 : -1;
  }

  unsigned long earCycle = nowMs % 6500;
  int earSquash = (earCycle > 6100 && earCycle < 6350) ? 3 : 0;

  bool ledPulse = ((nowMs / 900) % 2 == 0) || isHappy;
  CatRenderer::drawChassis(bobY, earSquash, 3, ledPulse);
  CatRenderer::drawBezelEcg(bobY, 1, nowMs);

  int faceCy = 78 + bobY;
  CatRenderer::drawMuzzleAndWhiskers(64, faceCy, false, 0);

  if (isHappy) {
    CatRenderer::drawHappyEye(45, faceCy - 7);
    CatRenderer::drawHappyEye(83, faceCy - 7);
    drawPurrSparkles(faceCy, nowMs);
    return;
  }

  if (nowMs >= nextLookChangeMs) {
    nextLookChangeMs = nowMs + random(1800, 3600);
    int dir = random(0, 6);
    if (dir == 0) { targetLookX = -3; targetLookY = 0; }
    else if (dir == 1) { targetLookX = 3; targetLookY = 0; }
    else if (dir == 2) { targetLookX = -2; targetLookY = -2; }
    else if (dir == 3) { targetLookX = 2; targetLookY = -2; }
    else { targetLookX = 0; targetLookY = 0; }
  }

  curLookX += (targetLookX - curLookX) * 0.22f;
  curLookY += (targetLookY - curLookY) * 0.22f;

  if (!isBlinking && nowMs >= nextBlinkMs) {
    isBlinking = true;
    blinkStartMs = nowMs;
    doDoubleBlink = (random(0, 4) == 0);
  }

  float openness = 1.0f;
  if (isBlinking) {
    unsigned long bElapsed = nowMs - blinkStartMs;
    if (bElapsed < 130) {
      openness = 0.0f;
    } else if (doDoubleBlink && bElapsed >= 220 && bElapsed < 350) {
      openness = 0.0f;
    } else if ((!doDoubleBlink && bElapsed >= 130) || (doDoubleBlink && bElapsed >= 350)) {
      isBlinking = false;
      nextBlinkMs = nowMs + random(2400, 4800);
    }
  }

  CatRenderer::drawHudEye(45, faceCy - 8, (int)round(curLookX), (int)round(curLookY), openness);
  CatRenderer::drawHudEye(83, faceCy - 8, (int)round(curLookX), (int)round(curLookY), openness);
}

} // namespace Animations