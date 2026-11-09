#include "display.h"
#include "gameLogic.h"
#include "joystick.h"
#include "led.h"

void setup(){
  initDisplay();
  initJoystick();
  initLED();
  Serial.begin(115200);
}

void loop(){
  blinkLED();
  gameFlow();
}
