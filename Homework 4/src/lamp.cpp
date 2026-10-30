#include "lamp.h"

void updateLamp(unsigned long currentTime, LampMode currentMode, LampMode &prevMode){
  static unsigned long prevRedLEDTime = 0;
  static bool redLEDState = LOW;

  if (currentMode != prevMode){
    switch (currentMode){
    case MODE_OFF:
      analogWrite(redLED, 0);
      break;
    case MODE_DIM:
      analogWrite(redLED, 64); // approximately 25%
      break;
    case MODE_FULL:
      analogWrite(redLED, 255);
      break;
    case MODE_BLINK:
      ledcDetach(redLED);
      pinMode(redLED, OUTPUT);
      redLEDState = HIGH;
      digitalWrite(redLED, redLEDState);
      break;
    }

    prevRedLEDTime = millis();

    prevMode = currentMode;
  }

  if (currentMode == MODE_BLINK){

    if (currentTime - prevRedLEDTime >= redLEDBlinkInterval){
      redLEDState = !redLEDState;
      prevRedLEDTime = currentTime;
      digitalWrite(redLED, redLEDState);
    }
  }
}
