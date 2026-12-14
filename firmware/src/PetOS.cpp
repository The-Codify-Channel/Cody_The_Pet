#include "PetOS.h"
#include "Animations.h"
#include <cstring>
#include <cstdlib>

namespace {
  PetState currentState = STATE_WAKE;
  unsigned long stateStartMs = 0;
  bool isFirstFrame = true;
  TelemetryData telemetry;

  char rxBuffer[48];
  uint8_t rxIndex = 0;

  uint8_t currentBrightness = 255;

  void setState(PetState nextState, unsigned long nowMs) {
    currentState = nextState;
    stateStartMs = nowMs;
  }

  bool hasActiveData(unsigned long nowMs) {
    return (telemetry.lastPacketMs > 0) && ((nowMs - telemetry.lastPacketMs) < DATA_TIMEOUT_MS);
  }

  void updateBacklight() {
    uint8_t target = (currentState == STATE_AFK) ? 45 : 255;
    if (currentBrightness < target) {
      currentBrightness = min<int>(255, currentBrightness + 8);
      analogWrite(TFT_BL, currentBrightness);
    } else if (currentBrightness > target) {
      currentBrightness = max<int>(45, currentBrightness - 4);
      analogWrite(TFT_BL, currentBrightness);
    }
  }

  void processPacket(const char* line, unsigned long nowMs) {
    if (line[0] == 'w' || line[0] == 'W') {
      setState(STATE_WAKE, nowMs);
      return;
    }

    // Parse format: T:<temp>,I:<idle_sec>
    if (strncmp(line, "T:", 2) == 0) {
      telemetry.tempC = atof(line + 2);
      const char* idlePtr = strstr(line, "I:");
      if (idlePtr != nullptr) {
        telemetry.idleSec = strtoul(idlePtr + 2, nullptr, 10);
      }
      telemetry.lastPacketMs = nowMs;
    }
  }

  void readSerial(unsigned long nowMs) {
    while (Serial.available() > 0) {
      char c = Serial.read();
      if (c == '\n' || c == '\r') {
        if (rxIndex > 0) {
          rxBuffer[rxIndex] = '\0';
          processPacket(rxBuffer, nowMs);
          rxIndex = 0;
        }
      } else if (rxIndex < sizeof(rxBuffer) - 1) {
        rxBuffer[rxIndex++] = c;
      }
    }
  }

  PetState evaluateTargetState(unsigned long nowMs) {
    if (!hasActiveData(nowMs)) {
      return STATE_NO_DATA;
    }
    if (telemetry.tempC >= 90.0f) {
      return STATE_OVERHEAT;
    }
    if (telemetry.tempC >= 71.0f) {
      return STATE_HEAVY;
    }
    if (telemetry.tempC >= 50.0f) {
      return STATE_WARMING;
    }
    if (telemetry.idleSec >= AFK_IDLE_SEC) {
      return STATE_AFK;
    }
    return STATE_CHILL;
  }
}

namespace PetOS {

void init() {
  isFirstFrame = true;
  currentBrightness = 255;
  analogWrite(TFT_BL, currentBrightness);
  setState(STATE_WAKE, millis());
}

void triggerWake() {
  setState(STATE_WAKE, millis());
}

void update(unsigned long nowMs) {
  if (isFirstFrame) {
    isFirstFrame = false;
    setState(STATE_WAKE, nowMs);
  }

  readSerial(nowMs);

  // Priority 1: Wake sequence always finishes first
  if (currentState == STATE_WAKE) {
    updateBacklight();
    bool wakeFinished = Animations::renderWake(nowMs - stateStartMs);
    if (wakeFinished) {
      setState(evaluateTargetState(nowMs), nowMs);
    }
    return;
  }

  PetState target = evaluateTargetState(nowMs);
  if (target != currentState) {
    setState(target, nowMs);
  }

  updateBacklight();

  switch (currentState) {
    case STATE_NO_DATA:
      Animations::renderNoData(nowMs);
      break;
    case STATE_AFK:
      Animations::renderAfk(nowMs);
      break;
    case STATE_WARMING:
      Animations::renderWarming(nowMs, telemetry.tempC);
      break;
    case STATE_HEAVY:
      Animations::renderHeavy(nowMs, telemetry.tempC);
      break;
    case STATE_OVERHEAT:
      Animations::renderOverheat(nowMs, telemetry.tempC);
      break;
    case STATE_CHILL:
    default:
      Animations::renderChill(nowMs);
      break;
  }
}

} // namespace PetOS