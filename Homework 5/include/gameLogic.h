#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "display.h"
#include "joystick.h"

inline const uint32_t START_ANIMATION_STEP_MS = 1000;
inline const uint32_t COUNT_UNIT_SLOW_MS = 3; // Greater time per unit (for target > 7000)
inline const uint32_t COUNT_UNIT_FAST_MS = 1;  // Faster time per unit (for target <= 6000)
inline const uint32_t HACKER_MODE_DETECT_MS = 2000;

void gameStart(bool &inGameIntro, bool &isGameRunning);
uint16_t countdownRunning(const uint16_t target, bool &isGameRunning);
uint16_t setTargetNumber();
uint16_t errorCalc(const uint16_t currentValue, const uint16_t target);
void printStats(const uint16_t target, const uint16_t currentValue, const uint16_t error, const uint8_t score);
uint8_t calculateScore(uint16_t error);
bool hackerMode(const JoyActions action, const uint16_t target);
void gameFlow();

#endif
