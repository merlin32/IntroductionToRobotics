#include "heartbeat.h"

void updateHeartbeat(unsigned long currentTime){
  static unsigned long prevBuiltInTime = 0;
  static bool builtInLEDState = LOW;

  if(currentTime - prevBuiltInTime >= builtInBlinkInterval){
    builtInLEDState = !builtInLEDState;
    prevBuiltInTime = currentTime;
    digitalWrite(builtInLED, builtInLEDState);
  }
}
