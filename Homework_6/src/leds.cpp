#include "leds.h"
#include "esp_err.h"
#include "esp_log.h"

static const char* TAG = "LEDS";
static int led_state = 0;
static TickType_t last_led_time = 0;

void led_config(const gpio_num_t LED_GPIO){

    gpio_config_t config = {};
    config.pin_bit_mask = (1ULL << LED_GPIO);
    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));
    ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, 0));
    ESP_LOGI(TAG, "LED on GPIO %d initialized", static_cast<int>(LED_GPIO));
}

void led_init(){
    for(int i = 0; i < leds_count; i++){
        led_config(LED_FLOORS[i]);
    }
    led_config(LED_ELEVATOR_STATUS);
    ESP_LOGI(TAG, "All LEDs initialized");
}

void led_blink(const gpio_num_t LED_GPIO, const TickType_t SEL_BLINK_INTERVAL){
    TickType_t now = xTaskGetTickCount();

    if(now - last_led_time >= SEL_BLINK_INTERVAL){
        last_led_time = now;
        led_state = !led_state;
        ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, led_state));
    }
}

void led_blink_reset(const gpio_num_t LED_GPIO){
    led_state = 0;
    last_led_time = 0;
    ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, 0));
}
