#ifndef LED_H
#define LED_H

#include "pinout.h"

inline const uint32_t LED_BLINK_INTERVAL_MS = 500;

void initLED();
void blinkLED(uint32_t intervalMs = LED_BLINK_INTERVAL_MS);

#endif
