#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <cstdint>

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// ADC1 Channel 7 = GPIO35, ADC1 Channel 6 = GPIO34 on the classic ESP32
constexpr adc_channel_t JOY_X_CHANNEL = ADC_CHANNEL_7;
constexpr adc_channel_t JOY_Y_CHANNEL = ADC_CHANNEL_6;
constexpr gpio_num_t JOY_SW_PIN = GPIO_NUM_32;

enum JoyActions {
    JOY_CENTER,
    JOY_UP,
    JOY_DOWN,
    JOY_LEFT,
    JOY_RIGHT,
    JOY_PRESS
};

constexpr TickType_t JOYSTICK_INTERVAL = pdMS_TO_TICKS(150);
constexpr TickType_t JOY_DEBOUNCE_INTERVAL = pdMS_TO_TICKS(30);

// Dead zones & startup center calibration
constexpr int JOY_X_DEADZONE = 500;
constexpr int JOY_Y_DEADZONE = 500;
constexpr int JOY_CALIBRATION_SAMPLES = 10;

void joystick_config();
void joystick_calibrate();
void joystick_init();
void joystick_action(JoyActions &current_state);

#endif
