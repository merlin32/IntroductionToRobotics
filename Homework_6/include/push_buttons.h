#ifndef PUSH_BUTTON_H
#define PUSH_BUTTON_H

#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr gpio_num_t BTN_FLOORS[3] = {GPIO_NUM_23, GPIO_NUM_22, GPIO_NUM_21};
constexpr gpio_num_t BTN_EMERGENCY = GPIO_NUM_13;
constexpr gpio_num_t BTN_DOORS_CONTROL = GPIO_NUM_14;
constexpr int floors_count = sizeof(BTN_FLOORS) / sizeof(BTN_FLOORS[0]);
constexpr int buttons_count = floors_count + 2;
constexpr TickType_t DEBOUNCE_INTERVAL = pdMS_TO_TICKS(30);

void button_config(const gpio_num_t BTN_GPIO, const int button_index);
void button_init();
void button_press(void* pvParameter);

#endif