#include "my_timers.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "TIMERS";
static bool fade_func_was_init = false;

void timer_config(const ledc_timer_t TIMER_NUM, const uint32_t FREQ_HZ) {

    ledc_timer_config_t config = {};

    config.speed_mode = PWM_MODE;
    config.timer_num = TIMER_NUM;
    config.duty_resolution = LEDC_TIMER_10_BIT;
    config.freq_hz = FREQ_HZ;
    config.clk_cfg = LEDC_AUTO_CLK;

    ESP_ERROR_CHECK(ledc_timer_config(&config));

    if (!fade_func_was_init) {
        ESP_ERROR_CHECK(ledc_fade_func_install(0));
        fade_func_was_init = true;
    }

    ESP_LOGI(TAG, "Timer %d initialized at %lu Hz", static_cast<int>(TIMER_NUM),
             static_cast<unsigned long>(FREQ_HZ));
}

void pwm_channel_config(const ledc_channel_t SEL_CHANNEL,
                        const gpio_num_t GPIO_NUM,
                        const ledc_timer_t SEL_TIMER) {
                            
    ledc_channel_config_t config = {};
    config.gpio_num = GPIO_NUM;
    config.speed_mode = PWM_MODE;
    config.channel = SEL_CHANNEL;
    config.timer_sel = SEL_TIMER;
    config.duty = 0;
    config.hpoint = 0;

    ESP_ERROR_CHECK(ledc_channel_config(&config));
    ESP_LOGI(TAG, "PWM Channel %d initialized on GPIO %d",
             static_cast<int>(SEL_CHANNEL), static_cast<int>(GPIO_NUM));
}
