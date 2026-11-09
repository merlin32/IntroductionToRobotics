#include "gameLogic.h"

static bool startValueWasInit = false;
static uint8_t bestScore = 0;

void gameStart(bool &inGameIntro, bool &isGameRunning){
    static uint32_t lastStartAnimationStepMs = 0;
    static uint8_t step = 3;
    uint32_t currentTime = millis();

    if (currentTime - lastStartAnimationStepMs >= START_ANIMATION_STEP_MS){
        lastStartAnimationStepMs = currentTime;
        if (step > 0){
            setDisplayNumber(step);
            step--;
        }
        else{
            step = 3;
            inGameIntro = false;
            isGameRunning = true;
            startValueWasInit = false; // Reset so countdown picks a fresh starting value
        }
    }
}

uint16_t countdownRunning(const uint16_t target, bool &isGameRunning){
    static uint32_t timePerUnit = COUNT_UNIT_FAST_MS;
    static uint16_t currentValue = 0;
    static uint32_t lastDecrementMs = 0;

    uint32_t currentTime = millis();

    if (!startValueWasInit){
        if (target >= 7000){
            currentValue = 9999;
            uint16_t diff = 9999 - target;
            // Dynamically scale timePerUnit so for any target (e.g. 9870),
            // the player always gets ~3 seconds (3000ms) to react!
            if (diff > 0){
                timePerUnit = 3000 / diff;
                if (timePerUnit < 1)
                {
                    timePerUnit = 1;
                }
            }
            else{
                timePerUnit = 25;
            }
        }
        else{
            // For target < 7000, start exactly 3000 above target
            currentValue = target + 3000;
            timePerUnit = COUNT_UNIT_FAST_MS; // 1ms per unit -> takes 3000ms (3s) to reach target
        }

        startValueWasInit = true;
        setDisplayNumber(currentValue);
        lastDecrementMs = currentTime;
    }

    if (currentTime - lastDecrementMs >= timePerUnit){
        lastDecrementMs = currentTime;
        if (currentValue > 0){
            currentValue--;
            setDisplayNumber(currentValue);
        }

        if (currentValue == 0){
            // Reached 0 (game over / round complete)
            startValueWasInit = false; // Reset for next game
            isGameRunning = false;
            setDisplayNumber(0);
        }
    }

    return currentValue;
}

uint16_t setTargetNumber(){
    uint16_t target;
    target = (uint16_t)(esp_random() & 0xFFFF) % 9999;
    setDisplayNumber(target);
    return target;
}

uint16_t errorCalc(const uint16_t currentValue, const uint16_t target){
    return (currentValue > target) ? (currentValue - target) : (target - currentValue);
}

void printStats(const uint16_t target, const uint16_t currentValue, const uint16_t error, const uint8_t score){
    Serial.printf("Target: %u || Stopped Value: %u || Error: %u || Score: %u || Best score: %u\n", 
                   target, currentValue, error, score, bestScore);
}

uint8_t calculateScore(uint16_t error)
{
    if (error < 170){
        return 100;
    }
    if (error >= 350){
        return 0;
    }
    // Smooth linear interpolation between 170 and 350:
    return (uint8_t)(((350 - error) * 100) / 180);
}

bool hackerMode(const JoyActions action, const uint16_t target){
    static uint32_t lastHackerModeStartMs = 0;
    static JoyActions lastAction = action;
    static bool inHackerMode = false;
    static uint8_t inputCount = 0;

    uint32_t currentTime = millis();

    if(!inHackerMode){
        if(action == JOY_LEFT && inputCount == 0){
            inputCount++;
            lastAction = action;
            lastHackerModeStartMs = currentTime;
        }
        else if(inputCount){
            if(currentTime - lastHackerModeStartMs <= HACKER_MODE_DETECT_MS){
                if((lastAction == JOY_LEFT && action == JOY_RIGHT) ||
                   (lastAction == JOY_RIGHT && action == JOY_LEFT)){
                    inputCount++;
                    lastAction = action;
                    lastHackerModeStartMs = currentTime;
                }
            } else {
                inputCount = 0;
            }

            if(inputCount == 4){
                inHackerMode = true;
                inputCount = 0;
                // Pass JOY_CENTER on the first frame so the triggering JOY_RIGHT doesn't move the cursor!
                digitEdit(JOY_CENTER, inHackerMode);
                return inHackerMode;
            }
        }
        return false;
    }

    uint16_t editedValue = digitEdit(action, inHackerMode);
    if(!inHackerMode){
        uint16_t error = errorCalc(editedValue, target);
        uint8_t score = calculateScore(error);
            if(score > bestScore){
                bestScore = score;
            }
        printStats(target, editedValue, error, score);
    }
    return inHackerMode;
}

void gameFlow(){
    JoyActions action = JOY_CENTER;
    joystickAction(action);

    static bool inGameIntro = false;
    static bool wasTargetSet = false;
    static bool isGameRunning = false;
    static bool atGameEnd = false;
    static uint16_t target = 0;

    if (!wasTargetSet){
        target = setTargetNumber();
        wasTargetSet = true;
    }

    if (action == JOY_UP && !inGameIntro && !isGameRunning && !atGameEnd){
        inGameIntro = true;
    }

    if (inGameIntro){
        gameStart(inGameIntro, isGameRunning);
    }

    if (isGameRunning){
        uint16_t currentValue = countdownRunning(target, isGameRunning);

        if (!isGameRunning){
            atGameEnd = true;
            setDisplayNumber(0);

            uint16_t error = errorCalc(0, target);
            uint8_t score = calculateScore(error);
            if(score > bestScore){
                bestScore = score;
            }
            printStats(target, 0, error, score);
        }
        else if (action == JOY_PRESS){
            isGameRunning = false;
            atGameEnd = true;
            setDisplayNumber(currentValue);

            uint16_t error = errorCalc(currentValue, target);
            uint8_t score = calculateScore(error);
            if(score > bestScore){
                bestScore = score;
            }
            printStats(target, currentValue, error, score);
        }
    }

    bool isEditing = false;
    if(atGameEnd && !isGameRunning && !inGameIntro){
        isEditing = hackerMode(action, target);
    }

    if (action == JOY_DOWN && !isGameRunning && !inGameIntro && atGameEnd && !isEditing){
        wasTargetSet = false;
        atGameEnd = false;
    }

    refreshDisplay();
}
