#include "pushButton.h"

void IRAM_ATTR handleButtonInterrupt(){
  pushButtonEvent = true;
}

void printState(LampMode currentMode){
    switch (currentMode)
    {
        case MODE_OFF:
          Serial.println("Current mode: OFF");
          break;
        case MODE_DIM:
          Serial.println("Current mode: DIM");
          break;
        case MODE_FULL:
          Serial.println("Current mode: FULL");
          break;
        case MODE_BLINK:
          Serial.println("Current mode: BLINK");
          break;
    }
}

//reset logic
void onConfirmedPress(unsigned long currentTime, 
                      int reading, 
                      int pushButtonState,
                      bool &longPressHandled, 
                      unsigned long &pressStartTime, 
                      LampMode &currentMode, 
                      LampMode &prevMode){
    if(pushButtonState == HIGH && reading == LOW){
        longPressHandled = false;
        pressStartTime = currentTime;
    }

    if(reading == LOW && !longPressHandled){
        if(currentTime - pressStartTime >= longPressInterval){
            longPressHandled = true;
            prevMode = currentMode;
            currentMode = MODE_OFF;
            printState(currentMode);
        }
    }
}

//mode cycling logic
void onConfirmedRelease(unsigned long currentTime, 
                        int reading, 
                        int &pushButtonState, 
                        bool longPressHandled, 
                        bool &isLastDebounceReseted, 
                        LampMode &currentMode, 
                        LampMode &prevMode){
    if (reading != pushButtonState)
    {
      if (pushButtonState == LOW && reading == HIGH && !longPressHandled)
      {
        prevMode = currentMode;
        currentMode = (LampMode)((currentMode + 1) % 4);
        printState(currentMode);
      }

      pushButtonState = reading;
    }

    if (reading == HIGH)
    {
      pushButtonEvent = false;
      isLastDebounceReseted = false;
    }
}

void updateButton(unsigned long currentTime, LampMode &currentMode, LampMode &prevMode){
  static bool isLastDebounceReseted = false;
  static unsigned long lastDebounceTime = 0;
  static unsigned long pressStartTime = 0;
  static bool longPressHandled = false;
  static int lastReading = HIGH;
  static int pushButtonState = HIGH;

  if(pushButtonEvent){
    int reading = digitalRead(pushButtonPin);

    if(!isLastDebounceReseted || reading != lastReading){
      lastDebounceTime = currentTime;
      isLastDebounceReseted = true;
    }

    lastReading = reading;

    if (currentTime - lastDebounceTime >= debounceDelay)
    {
      onConfirmedPress(currentTime, reading, pushButtonState, longPressHandled, pressStartTime, currentMode, prevMode);
      onConfirmedRelease(currentTime, reading, pushButtonState, longPressHandled, isLastDebounceReseted, currentMode, prevMode);
    }
  }
}
