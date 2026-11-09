#ifndef PINOUT_H
#define PINOUT_H

#include <Arduino.h>

// SHR = Shift register

inline const uint8_t SHR_DS = 32;    //data pin
inline const uint8_t SHR_SHCP = 25;  //clock pin
inline const uint8_t SHR_STCP = 33;  //latch pin

// 4 digit 7-segment
                                     //  D1, D2, D3, D4
inline const uint8_t displayDigits[4] = {26, 27, 14, 23};

// joystick

inline const uint8_t JOY_X = 4;
inline const uint8_t JOY_Y = 0;
inline const uint8_t JOY_SW = 15;

//built-in LED

inline const uint8_t builtInLED = 2;

#endif