#include "joystick.h"
#include "adc_shared.h"
#include "esp_err.h"
#include "esp_log.h"

#include <cstdlib>

static const char *TAG = "JOYSTICK";

static adc_oneshot_unit_handle_t joy_adc = nullptr;
static int joy_x_center = 2048;
static int joy_y_center = 2048;

void joystick_config() {

    joy_adc = adc1_get_handle();

    adc_oneshot_chan_cfg_t channel_config = {};
    channel_config.bitwidth = ADC_BITWIDTH_12;
    channel_config.atten = ADC_ATTEN_DB_12;
    ESP_ERROR_CHECK(adc_oneshot_config_channel(joy_adc, JOY_X_CHANNEL, &channel_config));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(joy_adc, JOY_Y_CHANNEL, &channel_config));

    gpio_config_t sw_config = {};
    sw_config.pin_bit_mask = (1ULL << JOY_SW_PIN);
    sw_config.mode = GPIO_MODE_INPUT;
    sw_config.pull_up_en = GPIO_PULLUP_ENABLE;
    sw_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    sw_config.intr_type = GPIO_INTR_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&sw_config));

    ESP_LOGI(TAG, "Joystick configured (X: ADC1_CH%d, Y: ADC1_CH%d, SW: GPIO %d)",
             static_cast<int>(JOY_X_CHANNEL),
             static_cast<int>(JOY_Y_CHANNEL),
             static_cast<int>(JOY_SW_PIN));
}

void joystick_calibrate() {

    int sum_x = 0;
    int sum_y = 0;
    int valid = 0;

    for (int i = 0; i < JOY_CALIBRATION_SAMPLES; i++) {
        int x_val = 0;
        int y_val = 0;
        if (adc_oneshot_read(joy_adc, JOY_X_CHANNEL, &x_val) == ESP_OK &&
            adc_oneshot_read(joy_adc, JOY_Y_CHANNEL, &y_val) == ESP_OK) {
            sum_x += x_val;
            sum_y += y_val;
            valid++;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    if (valid > 0) {
        joy_x_center = sum_x / valid;
        joy_y_center = sum_y / valid;
        ESP_LOGI(TAG, "Joystick center calibrated (X: %d, Y: %d)", joy_x_center, joy_y_center);
    }
}

void joystick_init() {

    joystick_config();
    joystick_calibrate();
    ESP_LOGI(TAG, "Joystick initialized");
}

void joystick_action(JoyActions &current_state) {

    static TickType_t last_joystick_read = 0;
    static TickType_t last_button_press = 0;
    static bool button_state = true;        // true = HIGH (released)
    static bool last_button_reading = true;
    static JoyActions last_direction = JOY_CENTER;

    TickType_t now = xTaskGetTickCount();
    bool reading = (gpio_get_level(JOY_SW_PIN) == 1);

    if (last_button_reading != reading) {
        last_button_press = now;
    }
    last_button_reading = reading;

    if (now - last_button_press >= JOY_DEBOUNCE_INTERVAL) {
        if (reading != button_state) {
            button_state = reading;
            if (!button_state) { // LOW = pressed
                current_state = JOY_PRESS;
                return;
            }
        }
    }

    // Ignore X/Y tilt while the button is pressed or bouncing.
    if (!reading || !button_state) {
        last_joystick_read = now;
        return;
    }

    if (now - last_joystick_read >= JOYSTICK_INTERVAL) {
        last_joystick_read = now;

        int x_value = 0;
        int y_value = 0;
        if (adc_oneshot_read(joy_adc, JOY_X_CHANNEL, &x_value) != ESP_OK ||
            adc_oneshot_read(joy_adc, JOY_Y_CHANNEL, &y_value) != ESP_OK) {
            return;
        }

        int dx = x_value - joy_x_center;
        int dy = y_value - joy_y_center;

        bool x_in_deadzone = std::abs(dx) <= JOY_X_DEADZONE;
        bool y_in_deadzone = std::abs(dy) <= JOY_Y_DEADZONE;

        JoyActions detected_direction = JOY_CENTER;

        if (x_in_deadzone && y_in_deadzone) {
            detected_direction = JOY_CENTER;
        } else if (std::abs(dx) > std::abs(dy)) {
            detected_direction = (dx < 0) ? JOY_UP : JOY_DOWN;
        } else {
            detected_direction = (dy < 0) ? JOY_RIGHT : JOY_LEFT;
        }

        // Edge detection: only emit action when direction changes.
        if (detected_direction != last_direction) {
            last_direction = detected_direction;
            current_state = detected_direction;
        }
    }
}
