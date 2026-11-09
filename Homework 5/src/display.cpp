#include "display.h"

static uint8_t displayBuffer[displayCount] = {0};

void initDisplay(){
  pinMode(SHR_DS, OUTPUT);
  pinMode(SHR_SHCP, OUTPUT);
  pinMode(SHR_STCP, OUTPUT);

  digitalWrite(SHR_DS, LOW);
  digitalWrite(SHR_SHCP, LOW);
  digitalWrite(SHR_STCP, LOW);

  // Enabling and turning off all the digits
  for (int i = 0; i < displayCount; i++)
  {
    pinMode(displayDigits[i], OUTPUT);
    digitalWrite(displayDigits[i], DIGIT_OFF);
  }

  writeReg(0b00000000);

  digitalWrite(displayDigits[0], DIGIT_ON);
}

void writeReg(uint8_t logicalPattern){
    uint8_t pattern = COMMON_ANODE ? 
            static_cast<uint8_t>(~logicalPattern) :
            logicalPattern;

    digitalWrite(SHR_STCP, LOW);

    for(int i = 7; i >= 0; i--){
        uint8_t bit = (pattern >> i) & 0x01;

        digitalWrite(SHR_SHCP, LOW);
        digitalWrite(SHR_DS, bit);
        digitalWrite(SHR_SHCP, HIGH);
    }

    digitalWrite(SHR_STCP, HIGH);
}

void deactivateAllDigits(){
    for(int i = 0; i < displayCount; i++){
        digitalWrite(displayDigits[i], DIGIT_OFF);
    }
}

void activateDigit(uint8_t displayNumber){
    if(displayNumber < displayCount && displayBuffer[displayNumber] != 0b00000000){
        digitalWrite(displayDigits[displayNumber], DIGIT_ON);
    }
}

void refreshDisplay(){
    static uint32_t lastRefreshMs = 0;
    static uint8_t currentDigit = 0;

    uint32_t now = millis();

    if(now - lastRefreshMs < REFRESH_INTERVAL_MS){
        return;
    }

    lastRefreshMs = now;
    deactivateAllDigits();
    writeReg(displayBuffer[currentDigit]);
    activateDigit(currentDigit);
    currentDigit = (currentDigit + 1) % displayCount;
}

void setDisplayNumber(uint16_t number){
    number %= 10000;

    for(int i = displayCount - 1; i >= 0; i--){
        uint8_t digit = number % 10;
        displayBuffer[i] = byteEncodings[digit];
        number /= 10;
    }

    // Blank leading zeros using the blank segment pattern (0b00000000),
    // stopping before the last digit so 0 is still displayed as "   0"
    for(int i = 0; i < displayCount - 1; i++){
        if(displayBuffer[i] == byteEncodings[0]){
            displayBuffer[i] = 0b00000000;
        }
        else{
            break;
        }
    }
}

uint16_t digitEdit(const JoyActions action, bool &inHackerMode){
    static bool isEditInit = false;
    static int8_t selectedDigit = 0;
    static int8_t editedDigits[displayCount] = {0, 0, 0, 0}; // -1 = blank, 0..9 = digit
    static uint32_t lastBlinkingTimeMs = 0;
    static bool showSelectedDigit = true;

    uint32_t currentTime = millis();

    // Initialize once when entering digitEdit: load stopped number & start on leftmost digit (0)
    if(!isEditInit){
        selectedDigit = 0;
        showSelectedDigit = true;
        lastBlinkingTimeMs = currentTime;

        for(int i = 0; i < displayCount; i++){
            if(displayBuffer[i] == 0b00000000){
                editedDigits[i] = -1;
            }
            else{
                editedDigits[i] = 0;
                for(int d = 0; d < 10; d++){
                    if(displayBuffer[i] == byteEncodings[d]){
                        editedDigits[i] = d;
                        break;
                    }
                }
            }
        }
        isEditInit = true;
    }

    // Move selection LEFT / RIGHT
    if(action == JOY_LEFT){
        selectedDigit--;
        if(selectedDigit < 0){
            selectedDigit = 0;
        }
        showSelectedDigit = true;
        lastBlinkingTimeMs = currentTime;
    }

    if(action == JOY_RIGHT){
        selectedDigit++;
        if(selectedDigit >= displayCount){
            selectedDigit = displayCount - 1;
        }
        showSelectedDigit = true;
        lastBlinkingTimeMs = currentTime;
    }

    // Increment / Decrement the selected digit
    if(action == JOY_UP){
        editedDigits[selectedDigit]++;
        if(editedDigits[selectedDigit] > 9){
            editedDigits[selectedDigit] = -1; // blank state
        }
        showSelectedDigit = true;
        lastBlinkingTimeMs = currentTime;
    }

    if(action == JOY_DOWN){
        editedDigits[selectedDigit]--;
        if(editedDigits[selectedDigit] < -1){
            editedDigits[selectedDigit] = 9;
        }
        showSelectedDigit = true;
        lastBlinkingTimeMs = currentTime;
    }

    // Toggling blink state of the currently selected digit every 500ms
    if(currentTime - lastBlinkingTimeMs >= BLINKING_INTERVAL_MS){
        lastBlinkingTimeMs = currentTime;
        showSelectedDigit = !showSelectedDigit;
    }

    // Updating displayBuffer for all 4 digits
    for(int i = 0; i < displayCount; i++){
        if(i == selectedDigit && !showSelectedDigit){
            displayBuffer[i] = 0b00000000;
        }
        else if(editedDigits[i] == -1){
            // If blank, show Decimal Point when selected to know where the cursor is
            displayBuffer[i] = (i == selectedDigit) ? 0b00000001 : 0b00000000;
        }
        else{
            displayBuffer[i] = byteEncodings[editedDigits[i]];
        }
    }

    // On JOY_PRESS it saves the 4-digit number, displays it stably, and exits edit mode
    if(action == JOY_PRESS){
        uint16_t savedNumber = 0;
        for(int i = 0; i < displayCount; i++){
            uint8_t digitVal = (editedDigits[i] < 0) ? 0 : editedDigits[i];
            savedNumber = savedNumber * 10 + digitVal;
        }
        setDisplayNumber(savedNumber);
        isEditInit = false;
        inHackerMode = false;
        return savedNumber;
    }

    return 0;
}
