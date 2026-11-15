#include "display.h"
#include "esp_err.h"
#include "esp_log.h"

static const char* TAG = "DISPLAY";

void display_config(const gpio_num_t PIN_GPIO, const bool set_zero){
    gpio_config_t config = {};
    config.pin_bit_mask = (1ULL << PIN_GPIO);
    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));
    if(set_zero){
        ESP_ERROR_CHECK(gpio_set_level(PIN_GPIO, 0));
    }
    ESP_LOGI(TAG, "Display GPIO %d initialized", static_cast<int>(PIN_GPIO));
}

void display_init(){
    display_config(SHR_DS);
    display_config(SHR_SHCP);
    display_config(SHR_STCP);
    display_config(DISPLAY_GPIO, false);

    ESP_ERROR_CHECK(gpio_set_level(DISPLAY_GPIO, DISPLAY_OFF));
    display_digit(byteEncoding[0]);
    ESP_LOGI(TAG, "Display initialized");
}

void display_digit(const uint8_t logical_pattern){
    uint8_t pattern = COMMON_ANODE ? static_cast<uint8_t>(~logical_pattern) : logical_pattern;
    ESP_ERROR_CHECK(gpio_set_level(SHR_STCP, 0));
    ESP_ERROR_CHECK(gpio_set_level(DISPLAY_GPIO, DISPLAY_OFF));

    for(int i = 7; i >= 0; i--){
        uint8_t value = (pattern >> i) & 0x01;

        ESP_ERROR_CHECK(gpio_set_level(SHR_SHCP, 0));
        ESP_ERROR_CHECK(gpio_set_level(SHR_DS, value));
        ESP_ERROR_CHECK(gpio_set_level(SHR_SHCP, 1));
    }

    ESP_ERROR_CHECK(gpio_set_level(SHR_STCP, 1));
    ESP_ERROR_CHECK(gpio_set_level(DISPLAY_GPIO, DISPLAY_ON));
}
