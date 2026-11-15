#ifndef MY_TIMERS_H
#define MY_TIMERS_H

#include "driver/ledc.h"
#include "driver/gpio.h"

constexpr ledc_mode_t PWM_MODE = LEDC_LOW_SPEED_MODE;
constexpr uint32_t PWM_MAX_DUTY = (1U << 10) - 1;

void timer_config(const ledc_timer_t TIMER_NUM, const uint32_t FREQ_HZ);
void pwm_channel_config(const ledc_channel_t SEL_CHANNEL, 
                        const gpio_num_t GPIO_NUM,
                        const ledc_timer_t SEL_TIMER);

#endif