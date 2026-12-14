#pragma once
#include <Adafruit_GFX.h>
#include "Config.h"

extern GFXcanvas16 canvas;

namespace CatRenderer {
  void drawChassis(int yOffset, int earSquash, int batteryBars, bool pulseActive);
  void drawBezelEcg(int yOffset, int mode, unsigned long nowMs);
  void drawMuzzleAndWhiskers(int cx, int cy, bool openMouth, int mouthRadius);
  void drawHudEye(int cx, int cy, int lookX, int lookY, float openness);
  void drawHappyEye(int cx, int cy);
  void drawSquintEye(int cx, int cy, bool isLeft);
}