#include "pushButton.h"
#include "lamp.h"
#include "heartbeat.h"

void setup()
{

  pinMode(pushButtonPin, INPUT_PULLUP);
  pinMode(builtInLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  digitalWrite(redLED, LOW);
  Serial.begin(115200);

  attachInterrupt(
    digitalPinToInterrupt(pushButtonPin),
    handleButtonInterrupt,
    FALLING
  );

  Serial.println("Current mode: OFF");
}

void loop()
{
  static LampMode currentMode = MODE_OFF;
  static LampMode prevMode = MODE_OFF;

  unsigned long currentTime = millis();
  
  updateButton(currentTime, currentMode, prevMode);
  updateLamp(currentTime, currentMode, prevMode);
  updateHeartbeat(currentTime);
}
