#ifndef ELEVATOR_H
#define ELEVATOR_H

#include "push_buttons.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

constexpr TickType_t DOORS_CLOSING_MS = 2000;
constexpr TickType_t ELEVATOR_TRAVEL_MS = 3000;
constexpr TickType_t DOORS_OPENING_MS = 2000;
constexpr TickType_t DOORS_REOPEN_MS = 1000;
constexpr TickType_t EMERGENCY_RESET_MS = 1000;

enum elevator_state{
    DOORS_OPEN,
    DOORS_CLOSING,
    MOVING,
    DOORS_OPENING,
    EMERGENCY
};

struct LogEvent{
    bool is_warning;
    int core_id;
    char message[64];
};

struct ButtonEvent{
    int button_index;
    bool is_pressed;
};

void elevator_init();
void elevator_floor_request(const int requested_floor);
void elevator_doors_control(const bool is_pressed);
void elevator_emergency_control(const bool is_pressed);
void elevator_button_event(const int button_index, const bool is_pressed);
void elevator_simulation(void* pvParameter);
void elevator_logger(void* pvParameter);

#endif