#ifndef LAMP_H
#define LAMP_H

#include "pinConfig.h"

enum LampMode
{
  MODE_OFF,
  MODE_DIM,
  MODE_FULL,
  MODE_BLINK
};

inline const unsigned long redLEDBlinkInterval = 500;

void updateLamp(unsigned long currentTime, LampMode currentMode, LampMode &prevMode);

#endif
