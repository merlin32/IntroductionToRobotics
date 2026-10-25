#include "RGB_Transitions.h"
#include "RGB_Animations.h"

const int fadeStepIntervalMS = 10;
const int fadeTransAmount = 10;
const int greenFadeTransAmount = 25;
unsigned long prevMillisTrans = 0;

int blueBrightness = 0;
int greenBrightness = 255;
int redBrightness = 255;
int transDirection = -1;
int transStep = 1;
bool isBYTransitioning = false;
bool isYRTransitioning = false;

void startBYTransition(int direction){
    transDirection = direction;
    transStep = 1;
    prevMillisTrans = millis();
    isBYTransitioning = true;
    isYRTransitioning = false;

    if (direction == -1) { // Blue -> Yellow (Blue -> Cyan/Green -> Yellow)
        blueBrightness = 0;    // Blue starts ON
        greenBrightness = 255; // Green starts OFF
        redBrightness = 255;   // Red stays OFF in Step 1
    } else { // Yellow -> Blue (Yellow -> Green -> Cyan/Blue)
        blueBrightness = 255;                    // Blue starts OFF
        greenBrightness = yellowBrightnessLevel; // Start from current Yellow brightness
        redBrightness = yellowBrightnessLevel;   // Start from current Yellow brightness
    }
}

void BYTransition(){
    if (!isBYTransitioning) return;

    unsigned long currentMillis = millis();

    if(currentMillis - prevMillisTrans >= fadeStepIntervalMS){
        prevMillisTrans = currentMillis;

        if (transDirection == -1) { // Blue -> Yellow
            if (transStep == 1) {
                // Step 1: Cross-fade Blue OFF (0->255) and Green ON (255->0)
                blueBrightness = constrain(blueBrightness + greenFadeTransAmount, 0, 255);
                greenBrightness = constrain(greenBrightness - greenFadeTransAmount, 0, 255);

                if (blueBrightness >= 255 && greenBrightness <= 0) {
                    transStep = 2;
                }
            } else {
                // Step 2: Fade Red ON (255->0) to reach Yellow
                redBrightness = constrain(redBrightness - fadeTransAmount, 0, 255);

                if (redBrightness <= 0) {
                    isBYTransitioning = false;
                }
            }
        } else { // Yellow -> Blue (transDirection == 1)
            if (transStep == 1) {
                // Step 1: Fade Red OFF (current -> 255) to reach Green
                redBrightness = constrain(redBrightness + fadeTransAmount, 0, 255);

                if (redBrightness >= 255) {
                    transStep = 2;
                }
            } else {
                // Step 2: Cross-fade Green OFF (current -> 255) and Blue ON (255 -> 0)
                greenBrightness = constrain(greenBrightness + greenFadeTransAmount, 0, 255);
                blueBrightness = constrain(blueBrightness - greenFadeTransAmount, 0, 255);

                if (greenBrightness >= 255 && blueBrightness <= 0) {
                    isBYTransitioning = false;
                }
            }
        }

        analogWrite(RGBBlue, blueBrightness);
        analogWrite(RGBGreen, greenBrightness);
        analogWrite(RGBRed, redBrightness);

        if (!isBYTransitioning) {
            ledcDetach(RGBBlue);
            ledcDetach(RGBGreen);
            ledcDetach(RGBRed);

            pinMode(RGBBlue, OUTPUT);
            pinMode(RGBGreen, OUTPUT);
            pinMode(RGBRed, OUTPUT);

            blueAnimationReset();
            yellowAnimationReset();
        }
    }
}

void startYRTransition(int direction){
    transDirection = direction;
    prevMillisTrans = millis();
    isYRTransitioning = true;
    isBYTransitioning = false;

    if (direction == -1) { // Yellow -> Red (fade Green OFF)
        greenBrightness = yellowBrightnessLevel;
    } else { // Red -> Yellow (fade Green ON)
        greenBrightness = 255;
    }
}

void YRTransition(){
    if (!isYRTransitioning) return;

    unsigned long currentMillis = millis();

    if(currentMillis - prevMillisTrans >= fadeStepIntervalMS){
        prevMillisTrans = currentMillis;

        // direction == -1 (Yellow -> Red): greenBrightness goes -> 255 (OFF)
        // direction ==  1 (Red -> Yellow): greenBrightness goes -> 0   (ON)
        greenBrightness = constrain(greenBrightness - transDirection * fadeTransAmount, 0, 255);

        digitalWrite(RGBBlue, HIGH);
        digitalWrite(RGBRed, LOW);
        analogWrite(RGBGreen, greenBrightness);

        if ((transDirection == -1 && greenBrightness >= 255) ||
            (transDirection == 1 && greenBrightness <= 0)) {
            ledcDetach(RGBGreen);
            pinMode(RGBGreen, OUTPUT);
            isYRTransitioning = false;

            yellowAnimationReset();
            redAnimationReset();
        }
    }
}
