#ifndef DISPLAY_H
#define DISPLAY_H

#include "driver/gpio.h"

constexpr gpio_num_t SHR_DS = GPIO_NUM_32;       //data pin
constexpr gpio_num_t SHR_SHCP = GPIO_NUM_25;     //clock pin
constexpr gpio_num_t SHR_STCP = GPIO_NUM_33;     //latch pin
constexpr gpio_num_t DISPLAY_GPIO = GPIO_NUM_26; //display

constexpr bool COMMON_ANODE = false;

constexpr uint8_t DISPLAY_ON = COMMON_ANODE ? 1 : 0;
constexpr uint8_t DISPLAY_OFF = COMMON_ANODE ? 0 : 1;

constexpr uint8_t SEGMENT_ON = COMMON_ANODE ? 0 : 1;
constexpr uint8_t SEGMENT_OFF = COMMON_ANODE ? 1 : 0;

constexpr uint8_t byteEncoding[4] = {
    0b00000000, //nothing on display
    0b01100000, //1
    0b11011010, //2
    0b11110010  //3
};

void display_config(const gpio_num_t PIN_GPIO, const bool set_zero = true);
void display_init();
void display_digit(const uint8_t logical_pattern);

#endif
