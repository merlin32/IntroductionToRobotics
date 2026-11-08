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
