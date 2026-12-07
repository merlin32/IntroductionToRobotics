#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <cstdint>

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr gpio_num_t TRIG_PIN = GPIO_NUM_17;
constexpr gpio_num_t ECHO_PIN = GPIO_NUM_16;
constexpr int64_t ECHO_TIMEOUT_US = 30000;
constexpr TickType_t ULTRASONIC_POLL_INTERVAL = pdMS_TO_TICKS(100);

void ultrasonic_config();
void ultrasonic_init();
bool ultrasonic_measure_cm(float &distance_cm);
void ultrasonic_task(void *pvParameter);
bool ultrasonic_get_distance_cm(float &distance_cm);

#endif
