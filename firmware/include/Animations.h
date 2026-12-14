#pragma once
#include <Arduino.h>

namespace Animations {
  bool renderWake(unsigned long elapsedMs);
  void renderNoData(unsigned long nowMs);
  void renderChill(unsigned long nowMs);
  void renderWarming(unsigned long nowMs, float tempC);
  void renderHeavy(unsigned long nowMs, float tempC);
  void renderOverheat(unsigned long nowMs, float tempC);
  void renderAfk(unsigned long nowMs);
}