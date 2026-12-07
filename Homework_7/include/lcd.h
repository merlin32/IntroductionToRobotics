#ifndef LCD_H
#define LCD_H

#include <cstdint>

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr gpio_num_t LCD_RS = GPIO_NUM_33;
constexpr gpio_num_t LCD_E = GPIO_NUM_25;

constexpr gpio_num_t LCD_DATA[4] = {
    GPIO_NUM_26, // D4
    GPIO_NUM_27, // D5
    GPIO_NUM_14, // D6
    GPIO_NUM_13  // D7
};

void lcd_write_nibble(uint8_t value);
void lcd_write_byte(uint8_t value, bool data);
void lcd_command(uint8_t command);
void lcd_data(uint8_t value);
void lcd_set_cursor(uint8_t column, uint8_t row);
void lcd_set_cursor_visible(bool visible);
void lcd_clear();
void lcd_print(const char *text);
void lcd_load_custom_char(uint8_t slot, const uint8_t pattern[8]);
void lcd_draw_custom_char(uint8_t slot, const uint8_t pattern[8], uint8_t column, uint8_t row);
void lcd_config();
void lcd_init();

#endif
