#include "lcd.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_rom_sys.h"

static const char *TAG = "LCD";

void lcd_write_nibble(uint8_t value) {

    for (int i = 0; i < 4; i++) {
        gpio_set_level(LCD_DATA[i], (value >> i) & 1);
    }

    esp_rom_delay_us(1);
    gpio_set_level(LCD_E, 1);
    esp_rom_delay_us(2);
    gpio_set_level(LCD_E, 0);
    esp_rom_delay_us(1);
}

void lcd_write_byte(uint8_t value, bool data) {

    gpio_set_level(LCD_RS, data ? 1 : 0);
    lcd_write_nibble(value >> 4);
    lcd_write_nibble(value & 0x0F);
    esp_rom_delay_us(50);
}

void lcd_command(uint8_t command) {

    lcd_write_byte(command, false);

    if (command == 0x01 || command == 0x02) {
        esp_rom_delay_us(2000);
    }
}

void lcd_data(uint8_t value) {

    lcd_write_byte(value, true);
}

void lcd_set_cursor(uint8_t column, uint8_t row) {

    if (column >= 16 || row >= 2) {
        return;
    }

    lcd_command((row == 0 ? 0x80 : 0xC0) + column);
}

void lcd_set_cursor_visible(bool visible) {

    lcd_command(visible ? 0x0E : 0x0C);
}

void lcd_clear() {

    lcd_command(0x01);
}

void lcd_print(const char *text) {

    while (*text) {
        lcd_data(static_cast<uint8_t>(*text++));
    }
}

void lcd_load_custom_char(uint8_t slot, const uint8_t pattern[8]) {

    if (slot >= 8) {
        return;
    }

    lcd_command(0x40 | (slot << 3));

    for (int i = 0; i < 8; i++) {
        lcd_data(pattern[i] & 0x1F);
    }

    // Return address counter to DDRAM.
    lcd_command(0x80);
}

void lcd_draw_custom_char(uint8_t slot, const uint8_t pattern[8], uint8_t column, uint8_t row) {

    if (slot >= 8 || column >= 16 || row >= 2) {
        return;
    }

    lcd_load_custom_char(slot, pattern);
    lcd_set_cursor(column, row);
    lcd_data(slot);
}

void lcd_config() {

    gpio_config_t config = {};

    config.pin_bit_mask = (1ULL << LCD_RS) | (1ULL << LCD_E);

    for (gpio_num_t pin : LCD_DATA) {
        config.pin_bit_mask |= (1ULL << pin);
    }

    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));

    gpio_set_level(LCD_RS, 0);
    gpio_set_level(LCD_E, 0);

    for (gpio_num_t pin : LCD_DATA) {
        gpio_set_level(pin, 0);
    }

    ESP_LOGI(TAG, "LCD GPIOs configured");
}

void lcd_init() {

    lcd_config();

    // Wait for the LCD after power-up.
    vTaskDelay(pdMS_TO_TICKS(50));

    // Initialize 4-bit mode.
    lcd_write_nibble(0x03);
    esp_rom_delay_us(5000);
    lcd_write_nibble(0x03);
    esp_rom_delay_us(5000);
    lcd_write_nibble(0x03);
    esp_rom_delay_us(200);
    lcd_write_nibble(0x02);

    lcd_command(0x28); // 4-bit, 2 lines
    lcd_command(0x08); // Display OFF
    lcd_command(0x01); // Clear
    lcd_command(0x06); // Entry mode
    lcd_command(0x0C); // Display ON, cursor OFF

    ESP_LOGI(TAG, "LCD initialized in 4-bit mode");
}
