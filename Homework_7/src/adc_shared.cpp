#include "adc_shared.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "ADC";

static adc_oneshot_unit_handle_t adc1_handle = nullptr;
static adc_oneshot_unit_handle_t adc2_handle = nullptr;

adc_oneshot_unit_handle_t adc1_get_handle() {

    if (adc1_handle == nullptr) {
        adc_oneshot_unit_init_cfg_t unit_config = {};
        unit_config.unit_id = ADC_UNIT_1;
        ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_config, &adc1_handle));
        ESP_LOGI(TAG, "ADC1 unit initialized");
    }

    return adc1_handle;
}

adc_oneshot_unit_handle_t adc2_get_handle() {

    if (adc2_handle == nullptr) {
        adc_oneshot_unit_init_cfg_t unit_config = {};
        unit_config.unit_id = ADC_UNIT_2;
        ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_config, &adc2_handle));
        ESP_LOGI(TAG, "ADC2 unit initialized");
    }

    return adc2_handle;
}
