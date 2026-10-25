#include "RGB_Animations.h"

// blue color
const int blueBeforeBlinkIntervalMS = 3000;
const int blueOnIntervalMS = 150;
const int blueOffIntervalMS = 200;
unsigned long bluePrevMillis = 0;
int blueAnimationStep = 1;
bool blueState = LOW;

// yellow color
const int yellowBeforeAnimationIntervalMS = 2000;
const int yellowFadeStepIntervalMS = 40;
int yellowFadeAmount = 5;
unsigned long yellowPrevMillis = 0;
int yellowBrightnessLevel = 0;
int yellowAnimationStep = 1;
bool yellowActive = false;

// red color
const int redBeforeAnimationIntervalMS = 2000;
const int redOnIntervalMS = 150;
const int redOffIntervalMS = 100;
const int redFadeStepIntervalMS = 20;
unsigned long redPrevMillis = 0;
int redAnimationStep = 1;
bool redState = LOW;
bool redActive = false;
int redFadeAmount = 5;
int redBrightnessLevel = 0;


void blueAnimationReset(){
    bluePrevMillis = millis();
    blueState = LOW;
    blueAnimationStep = 1;
}

void yellowAnimationReset(){
    yellowPrevMillis = millis();
    yellowBrightnessLevel = 0;
    yellowFadeAmount = 5;
    yellowAnimationStep = 1;
    if (yellowActive) {
        ledcDetach(RGBRed);
        ledcDetach(RGBGreen);
        pinMode(RGBRed, OUTPUT);
        pinMode(RGBGreen, OUTPUT);
        yellowActive = false;
    }
}

void redAnimationReset(){
    redPrevMillis = millis();
    redAnimationStep = 1;
    redState = LOW;
    redFadeAmount = 5;
    redBrightnessLevel = 0;
    if (redActive) {
        ledcDetach(RGBRed);
        pinMode(RGBRed, OUTPUT);
        redActive = false;
    }
}



void blueAnimation() {
    if (blueAnimationStep == 5) {
        blueAnimationStep = 1;
    }

    unsigned long currentMillis = millis();

    switch (blueAnimationStep) {
        case 1:
            if (currentMillis - bluePrevMillis >= blueBeforeBlinkIntervalMS) {
                bluePrevMillis = currentMillis;
                blueState = !blueState;
                digitalWrite(RGBBlue, blueState);
                blueAnimationStep = 2;
            }
            break;
        case 2:
            if (currentMillis - bluePrevMillis >= blueOffIntervalMS) {
                bluePrevMillis = currentMillis;
                blueState = !blueState;
                digitalWrite(RGBBlue, blueState);
                blueAnimationStep = 3;
            }
            break;
        case 3:
            if (currentMillis - bluePrevMillis >= blueOnIntervalMS) {
                bluePrevMillis = currentMillis;
                blueState = !blueState;
                digitalWrite(RGBBlue, blueState);
                blueAnimationStep = 4;
            }
            break;
        case 4:
            if (currentMillis - bluePrevMillis >= blueOffIntervalMS) {
                bluePrevMillis = currentMillis;
                blueState = !blueState;
                digitalWrite(RGBBlue, blueState);
                blueAnimationStep = 5;
            }
            break;
        default:
            blueState = !blueState;
            digitalWrite(RGBBlue, blueState);
            blueAnimationStep = 5;
            break;
    }

    digitalWrite(RGBBlue, blueState);
}

void yellowAnimation(){
    unsigned long currentMillis = millis();

    if (yellowAnimationStep == 1) {
        digitalWrite(RGBRed, LOW);
        digitalWrite(RGBGreen, LOW);
        if (currentMillis - yellowPrevMillis >= yellowBeforeAnimationIntervalMS) {
            yellowPrevMillis = currentMillis;
            yellowAnimationStep = 2;
        }
        return;
    }

    yellowActive = true;

    if(currentMillis - yellowPrevMillis >= yellowFadeStepIntervalMS){
        yellowPrevMillis = currentMillis;
        yellowBrightnessLevel += yellowFadeAmount;
        if(yellowBrightnessLevel <= 0 || yellowBrightnessLevel >= 255){
            yellowFadeAmount = -yellowFadeAmount;
        }
        analogWrite(RGBGreen, yellowBrightnessLevel);
        analogWrite(RGBRed, yellowBrightnessLevel);
    }
}

void redAnimation(){
    
    unsigned long currentMillis = millis();

    switch(redAnimationStep){
        case 1:
            digitalWrite(RGBRed, LOW);
            if(currentMillis - redPrevMillis >= redBeforeAnimationIntervalMS){
                redPrevMillis = currentMillis;
                redAnimationStep = 2;
            }
            break;
        case 2:
            if(currentMillis - redPrevMillis >= redFadeStepIntervalMS){
                redPrevMillis = currentMillis;
                redBrightnessLevel += redFadeAmount;

                if(redBrightnessLevel >= 255){
                    redBrightnessLevel = 255;
                    redFadeAmount = -redFadeAmount;
                    redAnimationStep = 3;
                    if (redActive) {
                        ledcDetach(RGBRed);
                        pinMode(RGBRed, OUTPUT);
                        redActive = false;
                    }
                    redState = HIGH;
                    digitalWrite(RGBRed, redState);
                } else {
                    redActive = true;
                    analogWrite(RGBRed, redBrightnessLevel);
                }
            }
            break;
        case 3:
            if(currentMillis - redPrevMillis >= redOffIntervalMS){
                redPrevMillis = currentMillis;
                redState = LOW;
                digitalWrite(RGBRed, redState);
                redAnimationStep = 4;
            }
            break;
        case 4:
            if(currentMillis - redPrevMillis >= redOnIntervalMS){
                redPrevMillis = currentMillis;
                redState = HIGH;
                digitalWrite(RGBRed, redState);
                redAnimationStep = 5;
            }
            break;
        case 5:
            if(currentMillis - redPrevMillis >= redOffIntervalMS){
                redPrevMillis = currentMillis;
                redState = LOW;
                digitalWrite(RGBRed, redState);
                redAnimationStep = 6;
            }
            break;
        case 6:
            if(currentMillis - redPrevMillis >= redOnIntervalMS){
                redPrevMillis = currentMillis;
                redState = HIGH;
                digitalWrite(RGBRed, redState);
                redAnimationStep = 7;
            }
            break;
        case 7:
            if(currentMillis - redPrevMillis >= redOffIntervalMS){
                redPrevMillis = currentMillis;
                redState = LOW;
                digitalWrite(RGBRed, redState);
                redAnimationStep = 8;
            }
            break;
        case 8:
            if(currentMillis - redPrevMillis >= redOnIntervalMS){
                redPrevMillis = currentMillis;
                redState = HIGH;
                digitalWrite(RGBRed, redState);
                redAnimationStep = 9;
            }
            break;
        default:
            if(currentMillis - redPrevMillis >= redFadeStepIntervalMS){
                redPrevMillis = currentMillis;
                redBrightnessLevel += redFadeAmount;

                if(redBrightnessLevel <= 0){
                    redBrightnessLevel = 0;
                    redFadeAmount = -redFadeAmount;
                    redAnimationStep = 1;
                    if (redActive) {
                        ledcDetach(RGBRed);
                        pinMode(RGBRed, OUTPUT);
                        redActive = false;
                    }
                    redState = LOW;
                    digitalWrite(RGBRed, redState);
                } else {
                    redActive = true;
                    analogWrite(RGBRed, redBrightnessLevel);
                }
            }
            break;
    }
}
