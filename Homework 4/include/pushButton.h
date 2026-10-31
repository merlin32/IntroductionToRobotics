#ifndef PUSHBUTTON_H
#define PUSHBUTTON_H

#include "pinConfig.h"
#include "lamp.h"

inline const unsigned long debounceDelay = 30;
inline const unsigned long longPressInterval = 1000;
inline const unsigned long doubleClickInterval = 350;

inline volatile bool pushButtonEvent = false;

void updateButton(unsigned long currentTime, LampMode &currentMode);
void onConfirmedPress(unsigned long currentTime, 
                      int reading, 
                      int pushButtonState, 
                      bool &longPressHandled, 
                      unsigned long &pressStartTime, 
                      LampMode &currentMode);
void onConfirmedRelease(unsigned long currentTime, 
                        int reading, 
                        int &pushButtonState, 
                        bool longPressHandled, 
                        bool &isLastDebounceReseted, 
                        LampMode &currentMode);
void printState(LampMode currentMode);
void handleButtonInterrupt();

#endif
