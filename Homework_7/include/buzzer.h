#ifndef BUZZER_H
#define BUZZER_H

#include <cstdint>

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr gpio_num_t BUZZER_GPIO = GPIO_NUM_23;
constexpr ledc_channel_t BUZZER_CHANNEL = LEDC_CHANNEL_0;
constexpr ledc_timer_t BUZZER_TIMER = LEDC_TIMER_0;

struct Note {
    uint32_t FREQ_HZ;     // 0 = silent rest for DURATION_MS
    uint32_t DURATION_MS;
};

void buzzer_init();
void buzzer_stop_play();
bool buzzer_play_tone(const uint32_t FREQ_HZ, const TickType_t DURATION_TIME);
bool buzzer_play_melody(const Note *notes, const int length);
void buzzer_start_melody(const Note *notes, const int length);
bool buzzer_update();

#endif
