#include "leds.h"
#include "push_buttons.h"
#include "buzzer.h"
#include "display.h"
#include "elevator.h"

extern "C" void app_main(void) {
    led_init();
    button_init();
    buzzer_init();
    display_init();
    elevator_init();
}