#ifndef PUSHBUTTON_H
#define PUSHBUTTON_H

#include "pinConfig.h"
#include "lamp.h"

inline const unsigned long debounceDelay = 30;
inline const unsigned long longPressInterval = 1000;

inline volatile bool pushButtonEvent = false;

void updateButton(unsigned long currentTime, LampMode &currentMode, LampMode &prevMode);
void onConfirmedPress(unsigned long currentTime, 
                      int reading, 
                      int pushButtonState, 
                      bool &longPressHandled, 
                      unsigned long &pressStartTime, 
                      LampMode &currentMode, 
                      LampMode &prevMode);
void onConfirmedRelease(unsigned long currentTime, 
                        int reading, 
                        int &pushButtonState, 
                        bool longPressHandled, 
                        bool &isLastDebounceReseted, 
                        LampMode &currentMode, 
                        LampMode &prevMode);
void printState(LampMode currentMode);
void handleButtonInterrupt();

#endif
