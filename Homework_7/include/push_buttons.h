#ifndef PUSH_BUTTONS_H
#define PUSH_BUTTONS_H

#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr int BTN_PREV = 0;
constexpr int BTN_NEXT = 1;
constexpr int BTN_SHOVEL = 2;

constexpr gpio_num_t BTN_PINS[3] = {GPIO_NUM_19, GPIO_NUM_18, GPIO_NUM_5};
constexpr int buttons_count = sizeof(BTN_PINS) / sizeof(BTN_PINS[0]);
constexpr TickType_t DEBOUNCE_INTERVAL = pdMS_TO_TICKS(30);

void button_config(const gpio_num_t BTN_GPIO, const int button_index);
void button_init();
void button_press(void *pvParameter);
bool button_was_pressed(const int button_index);

#endif
