#include "push_buttons.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "BUTTONS";
static bool buttons_states[buttons_count] = {};
static bool last_button_reading[buttons_count] = {};
static volatile bool button_pressed_flags[buttons_count] = {};

void button_config(const gpio_num_t BTN_GPIO, const int button_index) {

    gpio_config_t config = {};

    config.pin_bit_mask = (1ULL << BTN_GPIO);
    config.mode = GPIO_MODE_INPUT;
    config.pull_up_en = GPIO_PULLUP_ENABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));
    buttons_states[button_index] = (gpio_get_level(BTN_GPIO) == 0);
    last_button_reading[button_index] = buttons_states[button_index];
    button_pressed_flags[button_index] = false;
    ESP_LOGI(TAG, "Button on GPIO %d initialized", static_cast<int>(BTN_GPIO));
}

void button_init() {

    for (int i = 0; i < buttons_count; i++) {
        button_config(BTN_PINS[i], i);
    }
    ESP_LOGI(TAG, "All buttons initialized");
    xTaskCreatePinnedToCore(button_press, "Button Press", 2048, nullptr, 5, nullptr, 0);
}

void button_press(void *pvParameter) {

    (void)pvParameter;
    static TickType_t last_debounce_time[buttons_count] = {};
    ESP_LOGI(TAG, "[CORE %d] Button task started", xPortGetCoreID());

    while (true) {
        TickType_t now = xTaskGetTickCount();

        for (int i = 0; i < buttons_count; i++) {
            bool reading = (gpio_get_level(BTN_PINS[i]) == 0);

            if (reading != last_button_reading[i]) {
                last_debounce_time[i] = now;
            }
            last_button_reading[i] = reading;

            if (now - last_debounce_time[i] >= DEBOUNCE_INTERVAL) {
                if (reading != buttons_states[i]) {
                    buttons_states[i] = reading;
                    if (buttons_states[i]) {
                        button_pressed_flags[i] = true;
                    }
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

bool button_was_pressed(const int button_index) {
    
    if (button_index < 0 || button_index >= buttons_count) {
        return false;
    }

    if (button_pressed_flags[button_index]) {
        button_pressed_flags[button_index] = false;
        return true;
    }

    return false;
}
