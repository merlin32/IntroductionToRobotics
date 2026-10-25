#include <Arduino.h>

//pins declarations
const int builtInLed = 2;           //GPIO2        the built-in LED on the ESP32 board
const int externalLED = 18;         //GPIO18       the intensity indicator LED
const int potentiometerOUT = 34;    //GPIO34       the potentiometer output
const int RGBRed = 25;              //GPIO25       the Red terminal of the RGB LED
const int RGBGreen = 26;            //GPIO26       the Green terminal of the RGB LED
const int RGBBlue = 27;             //GPIO27       the Blue terminal of the RGB LED
const int buzzerPin = 23;           //GPIO23       the passive buzzer

const int bitResolution = 12;
const int bitResolutionNumber = (1 << bitResolution) - 1;
const int buzzerTone = 500;
bool buzzerTrigger = false;
int selectedLevel = 1;

//timers

//built in LED
const unsigned int builtInIntervalMS = 300;
unsigned long prevMillisBuiltIn = 0;
bool builtInState = LOW;

//debug print
const unsigned int debugOutputMS = 200;
unsigned long prevMillisDebug = 0;

void setup()
{
  pinMode(builtInLed, OUTPUT);
  pinMode(externalLED, OUTPUT);
  pinMode(potentiometerOUT, INPUT);
  analogReadResolution(bitResolution);

  //RGB LED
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
  //built-in LED continuous blink

  unsigned long currentMillis = millis();
  if(currentMillis - prevMillisBuiltIn >= builtInIntervalMS){
    prevMillisBuiltIn = currentMillis;
    builtInState = !builtInState;
    digitalWrite(builtInLed, builtInState);
  }

  //potentiometer readings and mapings

  int potentiometerReading = analogRead(potentiometerOUT);

  static float smoothedReading = potentiometerReading; 
  float alpha = 0.01; // Smoothing factor

  smoothedReading = alpha * potentiometerReading + (1.0 - alpha) * smoothedReading;

  long externalLEDBrightness = map((int)smoothedReading, 0, bitResolutionNumber, 0, 255);
  analogWrite(externalLED, externalLEDBrightness);
  
  //status indicators with hysteresis (Bonus requirement)[cite: 5]
  const int hysteresisMargin = 30;
  int threshold1 = bitResolutionNumber / 3;
  int threshold2 = 2 * bitResolutionNumber / 3;

  // Determine selected level based on current state and directional thresholds
  if (selectedLevel == 1) {
    if (potentiometerReading > threshold1 + hysteresisMargin) {
      selectedLevel = 2;
    }
  } 
  else if (selectedLevel == 2) {
    if (potentiometerReading < threshold1 - hysteresisMargin) {
      selectedLevel = 1;
    }
    else if (potentiometerReading > threshold2 + hysteresisMargin) {
      selectedLevel = 3;
    }
  } 
  else if (selectedLevel == 3) {
    if (potentiometerReading < threshold2 - hysteresisMargin) {
      selectedLevel = 2;
    }
  }

  // Apply hardware outputs based on the stable selectedLevel
  if (selectedLevel == 1) {
    digitalWrite(RGBRed, HIGH);
    digitalWrite(RGBGreen, HIGH);
    digitalWrite(RGBBlue, LOW);
    buzzerTrigger = false;
  }
  else if (selectedLevel == 2) {
    digitalWrite(RGBRed, LOW);
    digitalWrite(RGBGreen, LOW);
    digitalWrite(RGBBlue, HIGH);  
    buzzerTrigger = false;
  }
  else { // selectedLevel == 3
    digitalWrite(RGBRed, LOW);
    digitalWrite(RGBGreen, HIGH);
    digitalWrite(RGBBlue, HIGH);

    if(!buzzerTrigger){
      tone(buzzerPin, buzzerTone, 100);
      buzzerTrigger = true;
    }
  }

  // Serial debugging block
  if(currentMillis - prevMillisDebug >= debugOutputMS){
    prevMillisDebug = currentMillis;

    Serial.printf("Raw ADC reading: %d || PWM Output: %ld", potentiometerReading, externalLEDBrightness);
    switch(selectedLevel){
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