#ifndef PHOTORESISTOR_H
#define PHOTORESISTOR_H

#include "esp_adc/adc_oneshot.h"

// ADC2 Channel 0 = GPIO4 on the classic ESP32
constexpr adc_channel_t LDR_CHANNEL = ADC_CHANNEL_0;

constexpr int LDR_CALIBRATION_SAMPLES = 10;
constexpr float LDR_SHADE_RATIO = 0.65f;
constexpr int LDR_BOOST_DELTA = 500;

enum LightState {
    LIGHT_SHADE,
    LIGHT_NORMAL,
    LIGHT_BOOST
};

void photoresistor_config();
void photoresistor_init();
bool photoresistor_read(int &light_value);
void photoresistor_calibrate();
LightState photoresistor_get_state();

#endif
