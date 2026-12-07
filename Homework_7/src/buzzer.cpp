#include "buzzer.h"
#include "my_timers.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "BUZZER";

static bool tone_active = false;
static TickType_t tone_start_time = 0;
static bool tone_finished = false;
static uint32_t last_freq = 0;
static TickType_t last_duration = 0;

static const Note *active_melody = nullptr;
static int active_melody_len = 0;
static int active_note_idx = 0;

static void reset_tone_state() {
    buzzer_stop_play();
    tone_finished = false;
    last_freq = 0;
    last_duration = 0;
}

void buzzer_init() {
    timer_config(BUZZER_TIMER, 2000);
    pwm_channel_config(BUZZER_CHANNEL, BUZZER_GPIO, BUZZER_TIMER);
    ESP_LOGI(TAG, "Buzzer initialized on GPIO %d", static_cast<int>(BUZZER_GPIO));
}

void buzzer_stop_play() {
    ESP_ERROR_CHECK(ledc_set_duty_and_update(PWM_MODE, BUZZER_CHANNEL, 0, 0));
    tone_active = false;
}

bool buzzer_play_tone(const uint32_t FREQ_HZ, const TickType_t DURATION_TIME) {
    if (DURATION_TIME == 0) {
        reset_tone_state();
        return true;
    }

    if (FREQ_HZ != last_freq || DURATION_TIME != last_duration) {
        last_freq = FREQ_HZ;
        last_duration = DURATION_TIME;
        tone_finished = false;
        tone_active = false;
    }

    if (tone_finished) {
        return true;
    }

    TickType_t now = xTaskGetTickCount();

    if (!tone_active) {
        if (FREQ_HZ > 0) {
            ESP_ERROR_CHECK(ledc_set_freq(PWM_MODE, BUZZER_TIMER, FREQ_HZ));
            ESP_ERROR_CHECK(ledc_set_duty_and_update(PWM_MODE, BUZZER_CHANNEL, PWM_MAX_DUTY / 2, 0));
        } else {
            ESP_ERROR_CHECK(ledc_set_duty_and_update(PWM_MODE, BUZZER_CHANNEL, 0, 0));
        }
        tone_start_time = now;
        tone_active = true;
        return false;
    }

    if (now - tone_start_time >= DURATION_TIME) {
        buzzer_stop_play();
        tone_finished = true;
        return true;
    }

    return false;
}

void buzzer_start_melody(const Note *notes, const int length) {
    reset_tone_state();
    if (notes == nullptr || length <= 0) {
        active_melody = nullptr;
        active_melody_len = 0;
        active_note_idx = 0;
        return;
    }
    active_melody = notes;
    active_melody_len = length;
    active_note_idx = 0;
}

bool buzzer_update() {
    if (active_melody == nullptr || active_note_idx >= active_melody_len) {
        return true;
    }

    const Note &n = active_melody[active_note_idx];
    if (buzzer_play_tone(n.FREQ_HZ, pdMS_TO_TICKS(n.DURATION_MS))) {
        active_note_idx++;
        reset_tone_state();
    }

    return active_note_idx >= active_melody_len;
}

bool buzzer_play_melody(const Note *notes, const int length) {
    if (notes == nullptr || length <= 0) {
        buzzer_start_melody(nullptr, 0);
        return true;
    }

    if (notes != active_melody || length != active_melody_len) {
        buzzer_start_melody(notes, length);
    }

    return buzzer_update();
}
