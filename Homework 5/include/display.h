#ifndef DISPLAY_H
#define DISPLAY_H

#include "pinout.h"
#include "joystick.h"

// SEG = segment

inline const int displayCount = sizeof(displayDigits) / sizeof(displayDigits[0]);
inline const bool COMMON_ANODE = false;

// Display control logic

inline const uint8_t DIGIT_ON = COMMON_ANODE ? HIGH : LOW;
inline const uint8_t DIGIT_OFF = COMMON_ANODE ? LOW : HIGH;

inline const uint8_t SEGMENT_ON = COMMON_ANODE ? LOW : HIGH;
inline const uint8_t SEGMENT_OFF = COMMON_ANODE ? HIGH : LOW;

// values
inline const uint8_t byteEncodings[10]{
    0b11111100, // 0
    0b01100000, // 1
    0b11011010, // 2
    0b11110010, // 3
    0b01100110, // 4
    0b10110110, // 5
    0b10111110, // 6
    0b11100000, // 7
    0b11111110, // 8
    0b11110110, // 9   
};

// Multiplexing

inline const uint8_t REFRESH_INTERVAL_MS = 2;

// Timings

inline const uint32_t BLINKING_INTERVAL_MS = 500;

// Functions

void initDisplay();
void writeReg(uint8_t logicalPattern);
void deactivateAllDigits();
void activateDigit(uint8_t displayNumber);
void refreshDisplay();
void setDisplayNumber(uint16_t number);
uint16_t digitEdit(const JoyActions action, bool &inHackerMode);

#endif
