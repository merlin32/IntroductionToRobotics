#ifndef GAME_H
#define GAME_H

#include <cstdint>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr uint8_t GAME_ROWS = 2;
constexpr uint8_t GAME_COLS = 16;
constexpr uint8_t LAWN_COLS = 12;
constexpr uint8_t MOWER_COL = 0;
constexpr uint8_t PLANT_MIN_COL = 1;
constexpr uint8_t PLANT_MAX_COL = 9;
constexpr uint8_t ZOMBIE_SPAWN_COL = LAWN_COLS - 1;
constexpr uint8_t DIVIDER_COL = 12;
constexpr uint8_t PEA_CHAR = 0xA5; // HD44780 built-in centered dot

constexpr uint8_t MAX_ZOMBIES = 10;
constexpr uint8_t MAX_PEAS = 12;
constexpr uint8_t TOTAL_WAVES = 5;

constexpr TickType_t GAME_TICK_INTERVAL = pdMS_TO_TICKS(20);
constexpr TickType_t ANIM_INTERVAL = pdMS_TO_TICKS(650);
constexpr TickType_t PASSIVE_SUN_INTERVAL = pdMS_TO_TICKS(6000);
constexpr TickType_t SUNFLOWER_SUN_INTERVAL = pdMS_TO_TICKS(7000);
constexpr TickType_t PEASHOOTER_FIRE_INTERVAL = pdMS_TO_TICKS(1800);
constexpr TickType_t PEASHOOTER_ANIM_DURATION = pdMS_TO_TICKS(220);
constexpr TickType_t PEA_MOVE_INTERVAL = pdMS_TO_TICKS(180);
constexpr TickType_t ZOMBIE_BITE_INTERVAL = pdMS_TO_TICKS(900);
constexpr TickType_t MOWER_STEP_INTERVAL = pdMS_TO_TICKS(70);
constexpr TickType_t WAVE_BANNER_DURATION = pdMS_TO_TICKS(1500);
constexpr TickType_t END_RESTART_LOCKOUT = pdMS_TO_TICKS(500);

// Sensor ability timings & thresholds
constexpr TickType_t SENSOR_POLL_INTERVAL = pdMS_TO_TICKS(100);
constexpr TickType_t SHADE_MAX_DURATION = pdMS_TO_TICKS(5000);
constexpr TickType_t SHADE_COOLDOWN = pdMS_TO_TICKS(8000);
constexpr float WIND_TRIGGER_CM = 15.0f;
constexpr uint8_t WIND_CONFIRM_SAMPLES = 2;
constexpr uint8_t WIND_PUSH_TILES = 2;
constexpr TickType_t WIND_COOLDOWN = pdMS_TO_TICKS(8000);
constexpr TickType_t WIND_FLASH_DURATION = pdMS_TO_TICKS(400);
constexpr uint8_t QUAKE_CHARGE_KILLS = 5;
constexpr uint8_t QUAKE_DAMAGE = 3;
constexpr TickType_t QUAKE_STUN_DURATION = pdMS_TO_TICKS(1500);
constexpr TickType_t QUAKE_FLASH_DURATION = pdMS_TO_TICKS(350);

constexpr uint8_t START_SUN = 4;
constexpr uint8_t MAX_SUN = 9;
constexpr uint8_t WALLNUT_CRACK_HP = 4;
constexpr uint8_t HP_WALKER = 3;
constexpr uint8_t HP_CONEHEAD = 6;

// Indexed by PlantType: {NONE, PEASHOOTER, SUNFLOWER, WALLNUT}
constexpr uint8_t PLANT_COSTS[] = {0, 3, 2, 2};
constexpr uint8_t PLANT_HP[]    = {0, 3, 2, 8};

struct WaveConfig {
    uint8_t zombie_count;
    uint8_t conehead_every; // 0 = Walkers only
    uint32_t spawn_ms;
    uint32_t move_ms;
};

constexpr WaveConfig WAVES[TOTAL_WAVES] = {
    { 4, 0, 4500, 1450 }, // Wave 1
    { 6, 3, 3800, 1300 }, // Wave 2
    { 8, 3, 3200, 1180 }, // Wave 3
    {10, 2, 2700, 1060 }, // Wave 4
    {12, 2, 2200,  950 }  // Wave 5 (FINAL WAVE!)
};

enum GameState : uint8_t {
    STATE_START = 0,
    STATE_WAVE_BANNER,
    STATE_PLAYING,
    STATE_WIN,
    STATE_GAME_OVER
};

enum PlantType : uint8_t {
    PLANT_NONE = 0,
    PLANT_PEASHOOTER,
    PLANT_SUNFLOWER,
    PLANT_WALLNUT
};

struct Plant {
    PlantType type;
    uint8_t hp;
    TickType_t last_action_tick;
};

struct Zombie {
    bool active;
    uint8_t row;
    uint8_t col;
    uint8_t hp;
    TickType_t last_action_tick;
    TickType_t stun_until_tick;
};

struct Pea {
    bool active;
    uint8_t row;
    uint8_t col;
    TickType_t last_move_tick;
};

struct Mower {
    bool ready;
    bool active;
    uint8_t col;
    TickType_t last_step_tick;
};

void game_init();
void game_task(void *pvParameter);

#endif
