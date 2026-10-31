#include "pushButton.h"
#include "lamp.h"

void IRAM_ATTR handleButtonInterrupt(){
  pushButtonEvent = true;
}

//reset logic
void onConfirmedPress(unsigned long currentTime, 
                      int reading, 
                      int pushButtonState,
                      bool &longPressHandled, 
                      unsigned long &pressStartTime, 
                      LampMode &currentMode){
    if(pushButtonState == HIGH && reading == LOW){
        longPressHandled = false;
        pressStartTime = currentTime;
    }

    if(reading == LOW && !longPressHandled){
        if(currentTime - pressStartTime >= longPressInterval){
            longPressHandled = true;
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
                        LampMode &currentMode){

    static unsigned long firstPressTime = 0;
    static bool hasPressedOnce = false;
    static int clickCounter = 0;

    if (reading != pushButtonState)
    {
      if (pushButtonState == LOW && reading == HIGH && !longPressHandled)
      {
        if(!hasPressedOnce){
          firstPressTime = currentTime;
          hasPressedOnce = true;
        }
        clickCounter++;

        if(currentTime - firstPressTime <= doubleClickInterval && clickCounter == 2){
          currentMode = MODE_FULL;
          printState(currentMode);
          hasPressedOnce = false;
          clickCounter = 0;
        }
      }

      if (pushButtonState == LOW && reading == HIGH && longPressHandled){
        clickCounter = 0;
        hasPressedOnce = false;
      }

      pushButtonState = reading;
    }

    if (clickCounter == 1 && (currentTime - firstPressTime > doubleClickInterval))
    {
      currentMode = (LampMode)((currentMode + 1) % MODE_COUNT);
      printState(currentMode);
      hasPressedOnce = false;
      clickCounter = 0;
    }

    if (reading == HIGH && clickCounter == 0)
    {
      pushButtonEvent = false;
      isLastDebounceReseted = false;
    }
}

void updateButton(unsigned long currentTime, LampMode &currentMode){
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
      onConfirmedPress(currentTime, reading, pushButtonState, longPressHandled, pressStartTime, currentMode);
      onConfirmedRelease(currentTime, reading, pushButtonState, longPressHandled, isLastDebounceReseted, currentMode);
    }
  }
}
