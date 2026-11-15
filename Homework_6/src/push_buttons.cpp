#include "push_buttons.h"
#include "elevator.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "BUTTONS";
static bool buttons_states[buttons_count] = {};
static bool last_button_reading[buttons_count] = {};

void button_config(const gpio_num_t BTN_GPIO, const int button_index){
    gpio_config_t config = {};

    config.pin_bit_mask = (1ULL << BTN_GPIO);
    config.mode = GPIO_MODE_INPUT;
    config.pull_up_en = GPIO_PULLUP_ENABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));
    buttons_states[button_index] = (gpio_get_level(BTN_GPIO) == 0);
    last_button_reading[button_index] = buttons_states[button_index];
    ESP_LOGI(TAG, "Button on GPIO %d initialized", static_cast<int>(BTN_GPIO));
}

void button_init(){
    int i = 0;

    for(i = 0; i < floors_count; i++){
        button_config(BTN_FLOORS[i], i);
    }
    button_config(BTN_EMERGENCY, i++);
    button_config(BTN_DOORS_CONTROL, i);
    ESP_LOGI(TAG, "All buttons initialized");
    xTaskCreate(button_press, 
                "Button Press", 
                2048, 
                nullptr, 
                5, 
                nullptr);
}

void button_press(void* pvParameter){
    static TickType_t last_debounce_time[buttons_count] = {};
    while(true){
        TickType_t now = xTaskGetTickCount();
        for(int i = 0; i < buttons_count; i++){
            bool reading = false;

            if(i < floors_count){
                reading = (gpio_get_level(BTN_FLOORS[i]) == 0);
            } else if(i == floors_count){
                reading = (gpio_get_level(BTN_EMERGENCY) == 0);
            } else if(i == floors_count + 1){
                reading = (gpio_get_level(BTN_DOORS_CONTROL) == 0);
            }

            if(reading != last_button_reading[i]){
                last_debounce_time[i] = now;
            }
            last_button_reading[i] = reading;

            if(now - last_debounce_time[i] >= DEBOUNCE_INTERVAL){
                if(reading != buttons_states[i]){
                    buttons_states[i] = reading;
                    if(buttons_states[i]){
                        if(i < floors_count){
                            elevator_floor_request(i);
                        } else if(i == floors_count){
                            ESP_LOGW(TAG, "EMERGENCY button pressed");
  
                        } else if(i == floors_count + 1){
                            ESP_LOGI(TAG, "DOORS CONTROL button pressed");

                        }
                    }
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
