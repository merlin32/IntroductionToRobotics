#include "joystick.h"

void initJoystick(){
  pinMode(JOY_X, INPUT);
  pinMode(JOY_Y, INPUT);
  pinMode(JOY_SW, INPUT_PULLUP);
  analogReadResolution(12);
}

void joystickAction(JoyActions &currentState){

    static uint32_t lastJoystickReadMs = 0;
    static uint32_t lastButtonPressMs = 0;
    static bool buttonState = HIGH;
    static bool lastButtonReading = HIGH;
    static JoyActions lastDirection = JOY_CENTER;

    uint32_t currentTime = millis();
    bool reading = digitalRead(JOY_SW);

    if(lastButtonReading != reading){
        lastButtonPressMs = currentTime;
    }
    lastButtonReading = reading;

    if(currentTime - lastButtonPressMs >= JOY_DEBOUNCE_INTERVAL_MS){
        if(reading != buttonState){
            buttonState = reading;
            if(buttonState == LOW){ 
                currentState = JOY_PRESS;
                return;
            }
        }
    }

    // Ignore X/Y tilt while the button is pressed or bouncing
    if (reading == LOW || buttonState == LOW) {
        lastJoystickReadMs = currentTime;
        return;
    }

    if (currentTime - lastJoystickReadMs >= JOYSTICK_INTERVAL_MS) {
        lastJoystickReadMs = currentTime;

        int xValue = analogRead(JOY_X);
        int yValue = analogRead(JOY_Y);

        int dx = xValue - xCenter;
        int dy = yValue - yCenter;

        bool xInDeadZone = abs(dx) <= xDeadZone;
        bool yInDeadZone = abs(dy) <= yDeadZone;

        JoyActions detectedDirection = JOY_CENTER;

        if (xInDeadZone && yInDeadZone) {
            detectedDirection = JOY_CENTER;
        } 
        else if (abs(dx) > abs(dy)) {
            detectedDirection = (dx < 0) ? JOY_UP : JOY_DOWN;
        } 
        else {
            detectedDirection = (dy < 0) ? JOY_RIGHT : JOY_LEFT;
        }

        // Edge detection: only emit action when direction changes
        if (detectedDirection != lastDirection) {
            lastDirection = detectedDirection;
            currentState = detectedDirection;
        }
    }
}
