#include "melody.h"
#include "RGB_Animations.h"
#include "RGB_Transitions.h"

// pins declarations
const int builtInLed = 2;        // GPIO2        the built-in LED on the ESP32 board
const int externalLED = 18;      // GPIO18       the intensity indicator LED
const int potentiometerOUT = 34; // GPIO34       the potentiometer output
const int RGBRed = 25;           // GPIO25       the Red terminal of the RGB LED
const int RGBGreen = 26;         // GPIO26       the Green terminal of the RGB LED
const int RGBBlue = 27;          // GPIO27       the Blue terminal of the RGB LED
const int buzzerPin = 23;        // GPIO23       the passive buzzer

const int bitResolution = 12;
const int bitResolutionNumber = (1 << bitResolution) - 1;
const int buzzerTone = 500;
int selectedLevel = 1;
bool inUpperThird = false;

// timers

// built in LED
const unsigned int builtInIntervalMS = 300;
unsigned long prevMillisBuiltIn = 0;
bool builtInState = LOW;

// debug print
const unsigned int debugOutputMS = 200;
unsigned long prevMillisDebug = 0;

void setup()
{
  setToneChannel(15);
  pinMode(builtInLed, OUTPUT);
  pinMode(externalLED, OUTPUT);
  pinMode(potentiometerOUT, INPUT);
  analogReadResolution(bitResolution);

  // RGB LED
  pinMode(RGBRed, OUTPUT);
  pinMode(RGBGreen, OUTPUT);
  pinMode(RGBBlue, OUTPUT);

  digitalWrite(RGBRed, LOW);
  digitalWrite(RGBGreen, LOW);
  digitalWrite(RGBBlue, LOW);

  Serial.begin(115200);
}

void loop()
{
  // built-in LED continuous blink

  unsigned long currentMillis = millis();
  if (currentMillis - prevMillisBuiltIn >= builtInIntervalMS)
  {
    prevMillisBuiltIn = currentMillis;
    builtInState = !builtInState;
    digitalWrite(builtInLed, builtInState);
  }

  // potentiometer readings and mapings

  int potentiometerReading = analogRead(potentiometerOUT);

  static float smoothedReading = potentiometerReading;
  float alpha = 0.01; // Smoothing factor

  smoothedReading = alpha * potentiometerReading + (1.0 - alpha) * smoothedReading;

  long externalLEDBrightness = map((int)smoothedReading, 0, bitResolutionNumber, 0, 255);
  analogWrite(externalLED, externalLEDBrightness);

  // status indicators with hysteresis (Bonus requirement)[cite: 5]
  const int hysteresisMarginYR = 200;  // hysteresis margin between Red and Yellow
  const int hysteresisMarginBY = 100; // hysteresis margin between Blue and Yellow
  int threshold1 = bitResolutionNumber / 3;
  int threshold2 = 2 * bitResolutionNumber / 3;

  // Determine selected level based on current state and directional thresholds
  if (selectedLevel == 1)
  {
    if (potentiometerReading > threshold1 + hysteresisMarginBY)
    {
      selectedLevel = 2;
      yellowAnimationReset();
      blueAnimationReset();
      startBYTransition(-1); // Blue -> Yellow
    }
  }
  else if (selectedLevel == 2)
  {
    if (potentiometerReading < threshold1 - hysteresisMarginBY)
    {
      selectedLevel = 1;
      startBYTransition(1); // Yellow -> Blue (reads yellowBrightnessLevel before reset)
      yellowAnimationReset();
      blueAnimationReset();
    }
    else if (potentiometerReading > threshold2 + hysteresisMarginYR)
    {
      selectedLevel = 3;
      startYRTransition(-1); // Yellow -> Red (reads yellowBrightnessLevel before reset)
      yellowAnimationReset();
      redAnimationReset();
    }
  }
  else if (selectedLevel == 3)
  {
    if (potentiometerReading < threshold2 - hysteresisMarginYR)
    {
      selectedLevel = 2;
      startYRTransition(1); // Red -> Yellow (reads redBrightnessLevel before reset)
      redAnimationReset();
      yellowAnimationReset();
    }
  }

  // Apply hardware outputs based on the stable selectedLevel
  if (isBYTransitioning)
  {
    BYTransition();
  }
  else if (isYRTransitioning)
  {
    YRTransition();
    if (selectedLevel == 3 && !inUpperThird)
    {
      triggerMelody();
      inUpperThird = true;
    }
  }
  else if (selectedLevel == 1)
  {
    yellowAnimationReset();
    redAnimationReset();
    digitalWrite(RGBRed, HIGH);
    digitalWrite(RGBGreen, HIGH);
    blueAnimation();
    inUpperThird = false;
  }
  else if (selectedLevel == 2)
  {
    redAnimationReset();
    digitalWrite(RGBBlue, HIGH);
    blueAnimationReset();
    yellowAnimation();
    inUpperThird = false;
  }
  else
  { // selectedLevel == 3
    yellowAnimationReset();
    digitalWrite(RGBGreen, HIGH);
    digitalWrite(RGBBlue, HIGH);
    blueAnimationReset();
    redAnimation();

    if(!inUpperThird){
      triggerMelody();
      inUpperThird = true;
    }
  }

  updateMelody();

  // Serial debugging block
  if (currentMillis - prevMillisDebug >= debugOutputMS)
  {
    prevMillisDebug = currentMillis;

    Serial.printf("Raw ADC reading: %d || PWM Output: %ld", potentiometerReading, externalLEDBrightness);
    switch (selectedLevel)
    {
    case 2:
      Serial.print(" || Operating Level: medium speed\n");
      break;
    case 3:
      Serial.print(" || Operating Level: high speed\n");
      break;
    default:
      Serial.print(" || Operating Level: low speed\n");
      break;
    }
  }
}
