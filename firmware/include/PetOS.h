#pragma once
#include "Config.h"

namespace PetOS {
  void init();
  void update(unsigned long nowMs);
  void triggerWake();
}