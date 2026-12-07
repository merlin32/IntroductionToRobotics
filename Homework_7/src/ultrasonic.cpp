#include "ultrasonic.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "esp_attr.h"

static const char *TAG = "HC-SR04";

static volatile float current_distance_cm = 0.0f;
static volatile bool current_distance_valid = false;

static volatile int64_t echo_start_us = 0;
static volatile int64_t echo_end_us = 0;
static volatile bool echo_done = false;

static void IRAM_ATTR echo_isr_handler(void *) {
    if (gpio_get_level(ECHO_PIN) == 1) {
        echo_start_us = esp_timer_get_time();
    } else {
        echo_end_us = esp_timer_get_time();
        echo_done = true;
    }
}

void ultrasonic_config() {

    gpio_config_t trig_config = {};
    trig_config.pin_bit_mask = (1ULL << TRIG_PIN);
    trig_config.mode = GPIO_MODE_OUTPUT;
    trig_config.pull_up_en = GPIO_PULLUP_DISABLE;
    trig_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    trig_config.intr_type = GPIO_INTR_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&trig_config));

    gpio_config_t echo_config = {};
    echo_config.pin_bit_mask = (1ULL << ECHO_PIN);
    echo_config.mode = GPIO_MODE_INPUT;
    echo_config.pull_up_en = GPIO_PULLUP_DISABLE;
    echo_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    echo_config.intr_type = GPIO_INTR_ANYEDGE;
    ESP_ERROR_CHECK(gpio_config(&echo_config));

    esp_err_t err = gpio_install_isr_service(0);

    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        ESP_ERROR_CHECK(err);
    }

    ESP_ERROR_CHECK(gpio_isr_handler_add(ECHO_PIN, echo_isr_handler, nullptr));

    gpio_set_level(TRIG_PIN, 0);

    ESP_LOGI(TAG, "Ultrasonic GPIOs configured (TRIG: %d, ECHO: %d)",
             static_cast<int>(TRIG_PIN), static_cast<int>(ECHO_PIN));
}

void ultrasonic_init() {

    ultrasonic_config();
    ESP_LOGI(TAG, "Ultrasonic sensor initialized");
    xTaskCreatePinnedToCore(ultrasonic_task, "Ultrasonic", 3072, nullptr, 4, nullptr, 0);
}

bool ultrasonic_measure_cm(float &distance_cm) {

    // Avoid starting if ECHO is already HIGH.
    if (gpio_get_level(ECHO_PIN) == 1) {
        return false;
    }

    echo_done = false;
    echo_start_us = 0;
    echo_end_us = 0;

    // Generate a 10 us trigger pulse.
    gpio_set_level(TRIG_PIN, 0);
    esp_rom_delay_us(2);
    gpio_set_level(TRIG_PIN, 1);
    esp_rom_delay_us(10);
    gpio_set_level(TRIG_PIN, 0);

    // Wait for ECHO to finish
    int64_t start = esp_timer_get_time();
    while (!echo_done) {
        if (esp_timer_get_time() - start > ECHO_TIMEOUT_US) {
            return false;
        }
        vTaskDelay(1);
    }

    if (echo_start_us == 0 || echo_end_us <= echo_start_us) {
        return false;
    }

    int64_t duration_us = echo_end_us - echo_start_us;

    // Speed of sound: approximately 0.0343 cm/us.
    distance_cm = duration_us * 0.0343f / 2.0f;

    return distance_cm >= 2.0f && distance_cm <= 400.0f;
}

void ultrasonic_task(void *pvParameter) {
    (void)pvParameter;
    ESP_LOGI(TAG, "[CORE %d] Ultrasonic task started", xPortGetCoreID());

    while (true) {
        float distance_cm = 0.0f;
        bool valid = ultrasonic_measure_cm(distance_cm);

        if (valid) {
            current_distance_cm = distance_cm;
        }
        current_distance_valid = valid;

        vTaskDelay(ULTRASONIC_POLL_INTERVAL);
    }
}

bool ultrasonic_get_distance_cm(float &distance_cm) {
    if (!current_distance_valid) {
        return false;
    }
    distance_cm = current_distance_cm;
    return true;
}
