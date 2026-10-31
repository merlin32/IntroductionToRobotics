#ifndef LAMP_H
#define LAMP_H

#include "pinConfig.h"

enum LampMode
{
  MODE_OFF,
  MODE_DIM,
  MODE_FULL,
  MODE_BLINK,
  MODE_BREATHING,
  MODE_SOS,
  MODE_LOW,
  MODE_HIGH,
  MODE_COUNT
};

inline const unsigned long redLEDBlinkInterval = 500;
inline const unsigned long timePerIncrement = 30;

inline const unsigned long SOSOnInterval = 40;
inline const unsigned long SOSOffIntervalLong = 400;
inline const unsigned long SOSOffIntervalShort = 40;

void breathingEffect(unsigned long currentTime, bool reset);
void operationsSequence(unsigned long currentTime, unsigned long &prevStepTime, bool &redLEDState);
void updateLamp(unsigned long currentTime, LampMode currentMode, LampMode &prevMode);
void printState(LampMode currentMode);

#endif
