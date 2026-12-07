#include "photoresistor.h"
#include "adc_shared.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "LDR";

static adc_oneshot_unit_handle_t ldr_adc = nullptr;
static int ambient_light = 2500;

void photoresistor_config() {

    ldr_adc = adc2_get_handle();

    adc_oneshot_chan_cfg_t channel_config = {};
    channel_config.bitwidth = ADC_BITWIDTH_12;
    channel_config.atten = ADC_ATTEN_DB_12;
    ESP_ERROR_CHECK(adc_oneshot_config_channel(ldr_adc, LDR_CHANNEL, &channel_config));

    ESP_LOGI(TAG, "Photoresistor ADC configured (ADC2 channel %d)",
             static_cast<int>(LDR_CHANNEL));
}

void photoresistor_init() {

    photoresistor_config();
    photoresistor_calibrate();
    ESP_LOGI(TAG, "Photoresistor initialized");
}

bool photoresistor_read(int &light_value) {

    if (ldr_adc == nullptr) {
        return false;
    }

    esp_err_t err = adc_oneshot_read(ldr_adc, LDR_CHANNEL, &light_value);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Failed to read photoresistor");
        return false;
    }

    return true;
}

void photoresistor_calibrate() {

    int sum = 0;
    int valid_samples = 0;

    for (int i = 0; i < LDR_CALIBRATION_SAMPLES; i++) {
        int value = 0;
        if (photoresistor_read(value)) {
            sum += value;
            valid_samples++;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    if (valid_samples > 0) {
        ambient_light = sum / valid_samples;
        ESP_LOGI(TAG, "Ambient light calibrated: %d", ambient_light);
    }
}

LightState photoresistor_get_state() {

    int value = 0;
    if (!photoresistor_read(value)) {
        return LIGHT_NORMAL;
    }

    int shade_threshold = static_cast<int>(ambient_light * LDR_SHADE_RATIO);
    int boost_threshold = ambient_light + LDR_BOOST_DELTA;

    if (value <= shade_threshold) {
        return LIGHT_SHADE;
    }
    if (value >= boost_threshold) {
        return LIGHT_BOOST;
    }
    return LIGHT_NORMAL;
}
