#include "buzzer.h"
#include "game.h"
#include "imu.h"
#include "joystick.h"
#include "lcd.h"
#include "photoresistor.h"
#include "push_buttons.h"
#include "ultrasonic.h"

extern "C" void app_main(void) {
    lcd_init();
    buzzer_init();
    photoresistor_init();
    joystick_init();
    button_init();
    ultrasonic_init();
    imu_init();
    game_init();
}
