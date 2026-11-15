#ifndef LEDS_H
#define LEDS_H

#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

//GPIO declarations
constexpr gpio_num_t LED_FLOORS[3] = {GPIO_NUM_19, GPIO_NUM_18, GPIO_NUM_17};
constexpr gpio_num_t LED_ELEVATOR_STATUS = GPIO_NUM_16;

//Others
constexpr int leds_count = sizeof(LED_FLOORS) / sizeof(LED_FLOORS[0]);
constexpr TickType_t LED_BLINK_TIME = pdMS_TO_TICKS(500);
constexpr TickType_t LED_EMERGENCY_BLINK_TIME = pdMS_TO_TICKS(200);

void led_config(const gpio_num_t LED_GPIO);
void led_init();
void led_blink(const gpio_num_t LED_GPIO, const TickType_t SEL_BLINK_INTERVAL);
void led_blink_reset(const gpio_num_t LED_GPIO);

#endif
