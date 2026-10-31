#include "lamp.h"

void breathingEffect(unsigned long currentTime, bool reset){
  static int brightness = 0;
  static unsigned long prevIncrementTime = 0;
  static int brightnessIncrement = 5;

  if(reset){
    brightness = 0;
    prevIncrementTime = millis();
    brightnessIncrement = 5;
  }

  if(currentTime - prevIncrementTime >= timePerIncrement){
    prevIncrementTime = currentTime;
    brightness += brightnessIncrement;
    if(brightness >= 255 || brightness <= 0)
      brightnessIncrement = -brightnessIncrement;
    analogWrite(redLED, brightness);
  }

}

void operationsSequence(unsigned long currentTime, unsigned long &prevStepTime, bool &redLEDState){
    prevStepTime = currentTime;
    redLEDState = !redLEDState;
    digitalWrite(redLED, redLEDState);
}

void SOSEffect(unsigned long currentTime, bool reset, bool &redLEDState){
  static unsigned long prevStepTime = 0;
  static int step = 0;

  /*
 * Morse Code SOS Pattern: (S) · · ·  (O) — — —  (S) · · ·
 * 
 * Standard Morse timing ratios:
 * - Dot (·): 1 time unit (150 ms)
 * - Dash (—): 3 time units (450 ms)
 * - Gap between dots/dashes in same letter: 1 unit (150 ms OFF)
 * - Gap between letters (S and O): 3 units (450 ms OFF)
 * - Gap between word repeats: 7-8 units (1200 ms OFF)
 * 
 * The array alternates between [ON, OFF, ON, OFF, ...]:
 * Even index = LED ON (flash duration)
 * Odd index  = LED OFF (pause duration)
 */

  static const unsigned long pattern[] = {
    // S: . . .
    150, 150, 150, 150, 150, 450,
    // O: - - -
    450, 150, 450, 150, 450, 450,
    // S: . . .
    150, 150, 150, 150, 150, 1200
  };
  const int totalSteps = sizeof(pattern) / sizeof(pattern[0]);

  if(reset){
    step = 0;
    prevStepTime = currentTime;
    redLEDState = HIGH;
    digitalWrite(redLED, redLEDState);
    return;
  }

  if(currentTime - prevStepTime >= pattern[step]){
    prevStepTime = currentTime;
    step = (step + 1) % totalSteps;
    redLEDState = (step % 2 == 0);
    digitalWrite(redLED, redLEDState ? HIGH : LOW);
  }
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
        case MODE_BREATHING:
          Serial.println("Current mode: BREATHING");
          break;
        case MODE_SOS:
          Serial.println("Current mode: SOS");
          break;
        case MODE_LOW:
          Serial.println("Current mode: LOW");
          break;
        case MODE_HIGH:
          Serial.println("Current mode: HIGH");
          break;
        case MODE_COUNT:
          break;
    }
}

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
    case MODE_BREATHING:
      redLEDState = LOW;
      breathingEffect(currentTime, true);
      analogWrite(redLED, redLEDState);
      break;
    case MODE_SOS:
      redLEDState = HIGH;
      ledcDetach(redLED);
      pinMode(redLED, OUTPUT);
      digitalWrite(redLED, redLEDState);
      SOSEffect(currentTime, true, redLEDState);
      break;
    case MODE_LOW:
      analogWrite(redLED, 30);
      break;
    case MODE_HIGH:
      analogWrite(redLED, 150);
      break;
    case MODE_COUNT: break;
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

  if(currentMode == MODE_BREATHING){
    breathingEffect(currentTime, false);
  }

  if(currentMode == MODE_SOS){
    SOSEffect(currentTime, false, redLEDState);
  }
}
