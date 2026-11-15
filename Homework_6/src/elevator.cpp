#include "elevator.h"
#include "push_buttons.h"
#include "leds.h"
#include "buzzer.h"
#include "display.h"
#include "esp_log.h"
#include <cstdio>
#include <cstdarg>

QueueHandle_t floor_queue = nullptr;
static QueueHandle_t log_queue = nullptr;

static const char *TAG = "ELEVATOR";

static int current_floor = 0;
static elevator_state current_state = DOORS_OPEN;
static bool floor_requested[floors_count] = {false};
static int active_requests[floors_count] = {};
static int active_requests_count = 0;

static const Note ARRIVAL_MELODY[2] = {
    {784, 300},
    {659, 500}
};

static void send_log(const bool is_warning, const char* format, ...){
    if (log_queue == nullptr){
        return;
    }

    LogEvent event = {};
    event.is_warning = is_warning;

    va_list args;
    va_start(args, format);
    vsnprintf(event.message, sizeof(event.message), format, args);
    va_end(args);

    xQueueSend(log_queue, &event, 0);
}

static void send_queue_log(){
    char buffer[10] = "[";
    int offset = 1;
    for(int i = 0; i < active_requests_count; i++){
        offset += snprintf(buffer + offset, sizeof(buffer) - offset, "%s%d",
                           (i > 0) ? ", " : "", active_requests[i] + 1);
    }
    snprintf(buffer + offset, sizeof(buffer) - offset, "]");
    send_log(false, "Requests: %s", buffer);
}

void elevator_init(){
    floor_queue = xQueueCreate(floors_count, sizeof(int));
    log_queue = xQueueCreate(16, sizeof(LogEvent));

    display_digit(byteEncoding[current_floor + 1]);
    led_blink_reset(LED_ELEVATOR_STATUS);

    xTaskCreatePinnedToCore(elevator_logger, "Elevator Logger", 4096, nullptr, 3, nullptr, 0);
    xTaskCreatePinnedToCore(elevator_simulation, "Elevator Sim", 4096, nullptr, 5, nullptr, 1);

    send_log(false, "Initialized at Floor %d", current_floor + 1);
    send_log(false, "State: DOORS_OPEN");
}

void elevator_floor_request(const int requested_floor){
    if (floor_queue == nullptr || requested_floor < 0 || requested_floor >= floors_count){
        return;
    }

    if (current_floor == requested_floor && current_state == DOORS_OPEN){
        send_log(true, "Request for Floor %d ignored (already at Floor %d)", requested_floor + 1, requested_floor + 1);
        return;
    }

    if (floor_requested[requested_floor]){
        send_log(true, "Duplicate request for Floor %d ignored", requested_floor + 1);
        return;
    }

    if (xQueueSend(floor_queue, &requested_floor, 0) != pdPASS){
        send_log(true, "Floor queue is full!");
    } else {
        floor_requested[requested_floor] = true;
        if (active_requests_count < floors_count){
            active_requests[active_requests_count++] = requested_floor;
        }
        ESP_ERROR_CHECK(gpio_set_level(LED_FLOORS[requested_floor], 1));

        send_log(false, "Floor %d requested", requested_floor + 1);
        send_queue_log();
    }
}

void elevator_simulation(void* pvParameter){
    int target_floor = 0;
    TickType_t state_timer = 0;

    while(true){
        TickType_t now = xTaskGetTickCount();

        switch(current_state){
            case DOORS_OPEN:
                led_blink_reset(LED_ELEVATOR_STATUS);

                if(now - state_timer >= pdMS_TO_TICKS(DOORS_OPENING_MS)){
                    if(xQueueReceive(floor_queue, &target_floor, 0) == pdPASS){
                        current_state = DOORS_CLOSING;
                        state_timer = now;
                        buzzer_play_tone(0, 0);

                        send_log(false, "State: DOORS_CLOSING");
                        send_log(false, "Destination: Floor %d", target_floor + 1);
                    }
                }
                break;

            case DOORS_CLOSING:
                buzzer_play_tone(1000, pdMS_TO_TICKS(300));

                if(now - state_timer >= pdMS_TO_TICKS(DOORS_CLOSING_MS)){
                    buzzer_play_tone(0, 0);
                    current_state = MOVING;
                    state_timer = now;

                    send_log(false, "State: MOVING");
                }
                break;

            case MOVING:
                led_blink(LED_ELEVATOR_STATUS, LED_BLINK_TIME);

                if(now - state_timer >= pdMS_TO_TICKS(ELEVATOR_TRAVEL_MS)){
                    state_timer = now;

                    if(current_floor < target_floor){
                        current_floor++;
                    } else if(current_floor > target_floor){
                        current_floor--;
                    }

                    display_digit(byteEncoding[current_floor + 1]);

                    if(current_floor == target_floor){
                        led_blink_reset(LED_ELEVATOR_STATUS);
                        buzzer_play_melody(nullptr, 0);
                        current_state = DOORS_OPENING;
                        state_timer = now;

                        send_log(false, "Arrived at Floor %d", current_floor + 1);
                        send_log(false, "State: DOORS_OPENING");
                    } else {
                        send_log(false, "Reached Floor %d", current_floor + 1);
                    }
                }
                break;

            case DOORS_OPENING:
                led_blink_reset(LED_ELEVATOR_STATUS);
                buzzer_play_melody(ARRIVAL_MELODY, 2);

                if(now - state_timer >= pdMS_TO_TICKS(DOORS_OPENING_MS)){
                    buzzer_play_melody(nullptr, 0);
                    floor_requested[current_floor] = false;

                    for(int i = 0; i < active_requests_count - 1; i++){
                        active_requests[i] = active_requests[i + 1];
                    }
                    if(active_requests_count > 0){
                        active_requests_count--;
                    }

                    ESP_ERROR_CHECK(gpio_set_level(LED_FLOORS[current_floor], 0));
                    current_state = DOORS_OPEN;
                    state_timer = now;

                    send_log(false, "Request for Floor %d completed", current_floor + 1);
                    send_queue_log();
                    send_log(false, "State: DOORS_OPEN");
                }
                break;
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void elevator_logger(void* pvParameter){
    LogEvent event = {};

    while(true){
        if(xQueueReceive(log_queue, &event, portMAX_DELAY) == pdPASS){
            if(event.is_warning){
                ESP_LOGW(TAG, "%s", event.message);
            } else {
                ESP_LOGI(TAG, "%s", event.message);
            }
        }
    }
}