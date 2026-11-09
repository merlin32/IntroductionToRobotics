#include "led.h"

static bool ledState = LOW;

void initLED(){
    pinMode(builtInLED, OUTPUT);
    ledState = LOW;
    digitalWrite(builtInLED, ledState);
}

void blinkLED(uint32_t intervalMs){
    static uint32_t lastToggleMs = 0;
    uint32_t currentTime = millis();

    if(currentTime - lastToggleMs >= intervalMs){
        lastToggleMs = currentTime;
        ledState = !ledState;
        digitalWrite(builtInLED, ledState);
    }
}
