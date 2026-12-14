#include "Animations.h"
#include "CatRenderer.h"

namespace Animations {

bool renderWake(unsigned long elapsedMs) {
  canvas.fillScreen(COL_BG);

  const unsigned long totalDuration = 6500;

  if (elapsedMs < 1400) {
    float progress = elapsedMs / 1400.0f;
    int bars = 1 + (int)(progress * 2.9f);
    CatRenderer::drawChassis(4, 0, bars, (elapsedMs / 150) % 2 == 0);
    CatRenderer::drawBezelEcg(4, (elapsedMs < 450) ? 0 : 1, elapsedMs);

    int screenCenterY = 82;
    if (elapsedMs < 450) {
      int lineW = (int)((elapsedMs / 450.0f) * 76);
      canvas.fillRect(64 - (lineW / 2), screenCenterY - 1, lineW, 3, COL_CYAN_BRIGHT);
    } else {
      float eyeOpen = (elapsedMs - 450) / 950.0f;
      CatRenderer::drawMuzzleAndWhiskers(64, screenCenterY, false, 0);
      CatRenderer::drawHudEye(45, screenCenterY - 8, 0, 0, eyeOpen * 0.6f);
      CatRenderer::drawHudEye(83, screenCenterY - 8, 0, 0, eyeOpen * 0.6f);
    }

  } else if (elapsedMs < 3600) {
    float yawnPhase = (elapsedMs - 1400) / 2200.0f;
    float curve = sin(yawnPhase * PI);
    int yBob = 4 - (int)(curve * 5.0f);
    int earSquash = (int)(curve * 9.0f);

    CatRenderer::drawChassis(yBob, earSquash, 3, true);
    CatRenderer::drawBezelEcg(yBob, 1, elapsedMs);

    int faceCy = 78 + yBob;
    int mouthR = 2 + (int)(curve * 6.0f);
    CatRenderer::drawMuzzleAndWhiskers(64, faceCy, true, mouthR);
    CatRenderer::drawSquintEye(45, faceCy - 8, true);
    CatRenderer::drawSquintEye(83, faceCy - 8, false);

  } else {
    float greetElapsed = (elapsedMs - 3600) / 1000.0f;
    int yBob = -2 + (int)(sin(greetElapsed * 6.0f) * 1.5f);

    CatRenderer::drawChassis(yBob, 0, 3, true);
    CatRenderer::drawBezelEcg(yBob, 1, elapsedMs);

    int faceCy = 78 + yBob;
    CatRenderer::drawMuzzleAndWhiskers(64, faceCy, false, 0);
    CatRenderer::drawHappyEye(45, faceCy - 7);
    CatRenderer::drawHappyEye(83, faceCy - 7);

    float pawRise = min(1.0f, (elapsedMs - 3600) / 400.0f);
    int waveOffset = (int)(sin((elapsedMs - 3600) * 0.015f) * 9.0f);
    int pawX = 102 + waveOffset;
    int pawY = 160 - (int)(pawRise * 24.0f);

    canvas.fillRoundRect(pawX - 12, pawY - 14, 24, 28, 9, COL_SHELL_WHITE);
    canvas.drawRoundRect(pawX - 12, pawY - 14, 24, 28, 9, COL_SHELL_SHADOW);
    canvas.fillCircle(pawX, pawY + 2, 4, COL_CYAN);
    canvas.fillCircle(pawX - 6, pawY - 5, 2, COL_CYAN_BRIGHT);
    canvas.fillCircle(pawX, pawY - 7, 2, COL_CYAN_BRIGHT);
    canvas.fillCircle(pawX + 6, pawY - 5, 2, COL_CYAN_BRIGHT);
  }

  return (elapsedMs >= totalDuration);
}

} // namespace Animations