#ifndef ELEVATOR_H
#define ELEVATOR_H

#include "push_buttons.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

constexpr TickType_t DOORS_CLOSING_MS = 2000;
constexpr TickType_t ELEVATOR_TRAVEL_MS = 3000;
constexpr TickType_t DOORS_OPENING_MS = 2000;

enum elevator_state{
    DOORS_OPEN,
    DOORS_CLOSING,
    MOVING,
    DOORS_OPENING
};

struct LogEvent{
    bool is_warning;
    char message[64];
};

void elevator_init();
void elevator_floor_request(const int requested_floor);
void elevator_simulation(void* pvParameter);
void elevator_logger(void* pvParameter);

#endif