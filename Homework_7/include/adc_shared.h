#ifndef ADC_SHARED_H
#define ADC_SHARED_H

#include "esp_adc/adc_oneshot.h"

adc_oneshot_unit_handle_t adc1_get_handle();
adc_oneshot_unit_handle_t adc2_get_handle();

#endif
