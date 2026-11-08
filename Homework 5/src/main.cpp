#include "display.h"
#include "gameLogic.h"
#include "joystick.h"

void setup(){
  initDisplay();
  initJoystick();
  Serial.begin(115200);
}

void loop(){
  gameFlow();
}
