#include "buzzer.h"
#include "my_timers.h"
#include "esp_log.h"

static const char* TAG = "BUZZER";
static bool buzzer_on = false;

void buzzer_init(){
    timer_config(BUZZER_TIMER, 2000);
    pwm_channel_config(BUZZER_CHANNEL, BUZZER_GPIO, BUZZER_TIMER);
    ESP_LOGI(TAG, "Buzzer initialized on GPIO %d", static_cast<int>(BUZZER_GPIO));
}

void buzzer_stop_play(){
    ESP_ERROR_CHECK(ledc_set_duty_and_update(PWM_MODE, BUZZER_CHANNEL, 0, 0));
    buzzer_on = false;
}

bool buzzer_play_tone(const uint32_t FREQ_HZ, const TickType_t DURATION_TIME){
    static TickType_t tone_start_time = 0;
    static bool tone_finished = false;
    static uint32_t last_freq = 0;
    
    if(FREQ_HZ == 0 || DURATION_TIME == 0){
        buzzer_stop_play();
        tone_finished = false;
        last_freq = 0;
        return true;
    }

    if(FREQ_HZ != last_freq){
        last_freq = FREQ_HZ;
        tone_finished = false;
        buzzer_on = false;
    }

    if(tone_finished){
        return true;
    }

    TickType_t now = xTaskGetTickCount();

    if(!buzzer_on){
        ESP_ERROR_CHECK(ledc_set_freq(PWM_MODE, BUZZER_TIMER, FREQ_HZ));
        ESP_ERROR_CHECK(ledc_set_duty_and_update(PWM_MODE, BUZZER_CHANNEL, PWM_MAX_DUTY / 2, 0));
        tone_start_time = now;
        buzzer_on = true;
        return false;
    } else if(now - tone_start_time >= DURATION_TIME){
        buzzer_stop_play();
        tone_finished = true;
        return true;
    }

    return false;
}

bool buzzer_play_melody(const Note* notes, const int length){
    static const Note* last_melody = nullptr;
    static int current_note = 0;

    if(notes == nullptr || length <= 0){
        buzzer_play_tone(0, 0);
        last_melody = nullptr;
        current_note = 0;
        return true;
    }

    // New melody requested -> restart from note 0
    if(notes != last_melody){
        last_melody = notes;
        current_note = 0;
        buzzer_play_tone(0, 0);
    }

    if(current_note >= length){
        return true;
    }

    if(buzzer_play_tone(notes[current_note].FREQ_HZ, pdMS_TO_TICKS(notes[current_note].DURATION_MS))){
        current_note++;
        buzzer_play_tone(0, 0);
    }
    
    return current_note >= length;
}