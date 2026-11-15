#ifndef BUZZER_H
#define BUZZER_H

#include "driver/ledc.h"
#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr gpio_num_t BUZZER_GPIO = GPIO_NUM_27;
constexpr ledc_channel_t BUZZER_CHANNEL = LEDC_CHANNEL_0;
constexpr ledc_timer_t BUZZER_TIMER = LEDC_TIMER_0;

struct Note{
    uint32_t FREQ_HZ;
    uint32_t DURATION_MS;
};

void buzzer_init();
void buzzer_stop_play();
bool buzzer_play_tone(const uint32_t FREQ_HZ, const TickType_t DURATION_TIME);
bool buzzer_play_melody(const Note* notes, const int length);

#endif