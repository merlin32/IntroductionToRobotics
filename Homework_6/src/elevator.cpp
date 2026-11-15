#include "elevator.h"
#include "push_buttons.h"
#include "leds.h"
#include "buzzer.h"
#include "display.h"
#include "esp_log.h"
#include <cstdio>
#include <cstdarg>

static QueueHandle_t button_queue = nullptr;
static QueueHandle_t log_queue = nullptr;

static const char *TAG = "ELEVATOR";

static int current_floor = 0;
static elevator_state current_state = DOORS_OPEN;
static TickType_t state_timer = 0;
static bool floor_requested[floors_count] = {false};
static int active_requests[floors_count] = {};
static int active_requests_count = 0;
static bool doors_held = false;
static bool doors_reopened = false;
static bool emergency_triggered = false;
static TickType_t elapsed_travel_ticks = 0;
static TickType_t emergency_press_timer = 0;
static bool emergency_reset_holding = false;
static int emergency_beeps = 0;

static const Note ARRIVAL_MELODY[2] = {
    {1568, 250},
    {1319, 450}
};

static const Note MOVING_MELODY[6] = {
    {262, 300},
    {330, 300},
    {392, 300},
    {440, 300},
    {392, 300},
    {262, 400}
};
constexpr int MOVING_MELODY_LEN = sizeof(MOVING_MELODY) / sizeof(MOVING_MELODY[0]);

static void send_log(const bool is_warning, const char* format, ...){
    if (log_queue == nullptr){
        return;
    }

    LogEvent event = {};
    event.is_warning = is_warning;
    event.core_id = xPortGetCoreID();

    va_list args;
    va_start(args, format);
    vsnprintf(event.message, sizeof(event.message), format, args);
    va_end(args);

    xQueueSend(log_queue, &event, 0);
}

static void send_queue_log(const bool end_batch = false){
    char buffer[10] = "[";
    int offset = 1;
    for(int i = 0; i < active_requests_count; i++){
        offset += snprintf(buffer + offset, sizeof(buffer) - offset, "%s%d",
                           (i > 0) ? ", " : "", active_requests[i] + 1);
    }
    snprintf(buffer + offset, sizeof(buffer) - offset, "]");
    send_log(false, end_batch ? "Requests: %s\n" : "Requests: %s", buffer);
}

static bool should_swap(const int a, const int b, const bool going_up){
    if (going_up){
        bool a_ahead = (a > current_floor);
        bool b_ahead = (b > current_floor);
        if (a_ahead != b_ahead){
            return !a_ahead;
        }
        return a_ahead ? (a > b) : (a < b);
    } else {
        bool a_ahead = (a < current_floor);
        bool b_ahead = (b < current_floor);
        if (a_ahead != b_ahead){
            return !a_ahead;
        }
        return a_ahead ? (a < b) : (a > b);
    }
}

static void sort_active_requests(){
    if (active_requests_count <= 1){
        return;
    }

    int start_index = (current_state == DOORS_OPENING) ? 1 : 0;
    if (start_index >= active_requests_count - 1){
        return;
    }

    bool going_up = (active_requests[start_index] > current_floor);

    for (int i = start_index; i < active_requests_count - 1; i++){
        for (int j = i + 1; j < active_requests_count; j++){
            if (should_swap(active_requests[i], active_requests[j], going_up)){
                int temp = active_requests[i];
                active_requests[i] = active_requests[j];
                active_requests[j] = temp;
            }
        }
    }
}

void elevator_init(){
    button_queue = xQueueCreate(16, sizeof(ButtonEvent));
    log_queue = xQueueCreate(16, sizeof(LogEvent));

    display_digit(byteEncoding[current_floor + 1]);
    led_blink_reset(LED_ELEVATOR_STATUS);

    xTaskCreatePinnedToCore(elevator_logger, "Elevator Logger", 4096, nullptr, 3, nullptr, 0);
    xTaskCreatePinnedToCore(elevator_simulation, "Elevator Sim", 4096, nullptr, 5, nullptr, 1);
}

void elevator_floor_request(const int requested_floor){
    if (requested_floor < 0 || requested_floor >= floors_count){
        return;
    }

    if (current_state == EMERGENCY){
        send_log(true, "Request for Floor %d ignored (EMERGENCY state)\n", requested_floor + 1);
        return;
    }

    if (current_floor == requested_floor && current_state == DOORS_OPEN){
        send_log(true, "Request for Floor %d ignored (already at Floor %d)\n", requested_floor + 1, requested_floor + 1);
        return;
    }

    if (floor_requested[requested_floor]){
        send_log(true, "Duplicate request for Floor %d ignored\n", requested_floor + 1);
        return;
    }

    if (active_requests_count >= floors_count){
        send_log(true, "Floor queue is full!\n");
        return;
    }

    int previous_target = (active_requests_count > 0) ? active_requests[0] : -1;

    floor_requested[requested_floor] = true;
    active_requests[active_requests_count++] = requested_floor;
    sort_active_requests();
    ESP_ERROR_CHECK(gpio_set_level(LED_FLOORS[requested_floor], 1));

    bool target_changed = (current_state == DOORS_CLOSING || current_state == MOVING) && active_requests[0] != previous_target;

    send_log(false, "Floor %d requested", requested_floor + 1);
    send_queue_log(!target_changed);

    if (target_changed){
        send_log(false, "Destination: Floor %d\n", active_requests[0] + 1);
    }
}

void elevator_doors_control(const bool is_pressed){
    if (!is_pressed){
        if (doors_held){
            doors_held = false;
            state_timer = xTaskGetTickCount();
            send_log(false, "Doors control released\n");
        }
        return;
    }

    if ((current_state != DOORS_OPEN && current_state != DOORS_CLOSING) || active_requests_count == 0){
        return;
    }

    doors_held = true;
    state_timer = xTaskGetTickCount();

    if (current_state == DOORS_CLOSING){
        doors_reopened = true;
        buzzer_play_tone(0, 0);
        current_state = DOORS_OPEN;
        send_log(false, "Doors closing interrupted");
        send_log(false, "State: DOORS_OPEN\n");
    } else {
        send_log(false, "Holding doors open\n");
    }
}

void elevator_emergency_control(const bool is_pressed){
    if (!is_pressed){
        emergency_reset_holding = false;
        return;
    }

    if (current_state == MOVING){
        emergency_triggered = true;
    } else if (current_state == EMERGENCY){
        emergency_reset_holding = true;
        emergency_press_timer = xTaskGetTickCount();
    }
}

void elevator_button_event(const int button_index, const bool is_pressed){
    if (button_queue == nullptr){
        return;
    }

    if (is_pressed){
        if (button_index < floors_count){
            send_log(false, "Floor %d button pressed", button_index + 1);
        } else if (button_index == floors_count){
            send_log(false, "Emergency button pressed");
        } else if (button_index == floors_count + 1){
            send_log(false, "Doors control button pressed");
        }
    }

    ButtonEvent event = {button_index, is_pressed};
    xQueueSend(button_queue, &event, 0);
}

void elevator_simulation(void* pvParameter){
    ButtonEvent btn_event = {};

    send_log(false, "Initialized at Floor %d", current_floor + 1);
    send_log(false, "State: DOORS_OPEN\n");

    while(true){
        while(xQueueReceive(button_queue, &btn_event, 0) == pdPASS){
            if(btn_event.button_index == floors_count){
                elevator_emergency_control(btn_event.is_pressed);
            } else if(btn_event.button_index == floors_count + 1){
                elevator_doors_control(btn_event.is_pressed);
            } else if(btn_event.is_pressed){
                elevator_floor_request(btn_event.button_index);
            }
        }

        TickType_t now = xTaskGetTickCount();

        switch(current_state){
            case DOORS_OPEN: {
                led_blink_reset(LED_ELEVATOR_STATUS);

                if (doors_held){
                    state_timer = now;
                    break;
                }

                TickType_t open_duration = doors_reopened
                    ? pdMS_TO_TICKS(DOORS_REOPEN_MS)
                    : pdMS_TO_TICKS(DOORS_OPENING_MS);

                if(now - state_timer >= open_duration){
                    if(active_requests_count > 0){
                        doors_reopened = false;
                        current_state = DOORS_CLOSING;
                        state_timer = now;
                        buzzer_play_tone(0, 0);

                        send_log(false, "State: DOORS_CLOSING");
                        send_log(false, "Destination: Floor %d\n", active_requests[0] + 1);
                    }
                }
                break;
            }

            case DOORS_CLOSING:
                buzzer_play_tone(1000, pdMS_TO_TICKS(300));

                if(now - state_timer >= pdMS_TO_TICKS(DOORS_CLOSING_MS)){
                    buzzer_play_melody(nullptr, 0);
                    current_state = MOVING;
                    state_timer = now;

                    send_log(false, "State: MOVING\n");
                }
                break;

            case MOVING:
                if (emergency_triggered){
                    emergency_triggered = false;
                    elapsed_travel_ticks = now - state_timer;
                    emergency_beeps = 0;
                    buzzer_play_melody(nullptr, 0);
                    current_state = EMERGENCY;

                    send_log(true, "EMERGENCY stop triggered!");
                    send_log(true, "State: EMERGENCY\n");
                    break;
                }

                led_blink(LED_ELEVATOR_STATUS, LED_BLINK_TIME);
                buzzer_play_melody(MOVING_MELODY, MOVING_MELODY_LEN);

                if(now - state_timer >= pdMS_TO_TICKS(ELEVATOR_TRAVEL_MS)){
                    state_timer = now;
                    int target_floor = active_requests[0];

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
                        send_log(false, "State: DOORS_OPENING\n");
                    } else {
                        buzzer_play_melody(nullptr, 0);
                        send_log(false, "Reached Floor %d\n", current_floor + 1);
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
                    send_log(false, "State: DOORS_OPEN\n");
                }
                break;

            case EMERGENCY:
                led_blink(LED_ELEVATOR_STATUS, LED_EMERGENCY_BLINK_TIME);

                if (emergency_beeps < 3 && buzzer_play_tone(1000, pdMS_TO_TICKS(200))){
                    emergency_beeps++;
                    buzzer_play_tone(0, 0);
                    vTaskDelay(pdMS_TO_TICKS(100));
                }

                if (emergency_reset_holding && (now - emergency_press_timer >= pdMS_TO_TICKS(EMERGENCY_RESET_MS))){
                    emergency_reset_holding = false;
                    buzzer_play_melody(nullptr, 0);

                    for (int i = 1; i < active_requests_count; i++){
                        floor_requested[active_requests[i]] = false;
                        ESP_ERROR_CHECK(gpio_set_level(LED_FLOORS[active_requests[i]], 0));
                    }
                    active_requests_count = 1;

                    state_timer = xTaskGetTickCount() - elapsed_travel_ticks;
                    current_state = MOVING;

                    send_log(false, "Emergency reset");
                    send_queue_log();
                    send_log(false, "State: MOVING\n");
                }
                break;
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void elevator_logger(void* pvParameter){
    LogEvent event = {};
    ESP_LOGI(TAG, "[CORE %d] Logger task started", xPortGetCoreID());

    while(true){
        if(xQueueReceive(log_queue, &event, portMAX_DELAY) == pdPASS){
            if(event.is_warning){
                ESP_LOGW(TAG, "[CORE %d] %s", event.core_id, event.message);
            } else {
                ESP_LOGI(TAG, "[CORE %d] %s", event.core_id, event.message);
            }
        }
    }
}