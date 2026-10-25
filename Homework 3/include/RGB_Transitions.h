#ifndef RGB_TRANSITIONS_H
#define RGB_TRANSITIONS_H

#include <Arduino.h>

extern const int RGBBlue;
extern const int RGBGreen;
extern const int RGBRed;

extern int yellowBrightnessLevel;

extern bool isBYTransitioning;
extern bool isYRTransitioning;

void startBYTransition(int direction);
void BYTransition();

void startYRTransition(int direction);
void YRTransition();

#endif
