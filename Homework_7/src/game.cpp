#include "game.h"
#include "buzzer.h"
#include "imu.h"
#include "joystick.h"
#include "lcd.h"
#include "photoresistor.h"
#include "push_buttons.h"
#include "sfx.h"
#include "sprites.h"
#include "ultrasonic.h"

#include "esp_log.h"

#include <cstdio>
#include <cstring>

static const char *TAG = "GAME";

// ---------------- Game State ----------------

static GameState game_state = STATE_START;
static Plant lawn[GAME_ROWS][LAWN_COLS] = {};
static Zombie zombies[MAX_ZOMBIES] = {};
static Pea peas[MAX_PEAS] = {};
static Mower mowers[GAME_ROWS] = {};

static uint8_t cursor_row = 0;
static uint8_t cursor_col = PLANT_MIN_COL;
static PlantType selected_plant = PLANT_PEASHOOTER;
static uint8_t sun_count = START_SUN;
static uint8_t current_wave = 1;
static uint8_t wave_spawned = 0;
static uint16_t zombies_killed = 0;

static TickType_t last_passive_sun_tick = 0;
static TickType_t last_spawn_tick = 0;
static TickType_t last_sensor_poll_tick = 0;
static TickType_t banner_until_tick = 0;
static TickType_t end_lockout_until = 0;

// Sensor power states
static bool shade_active = false;
static bool solar_boost = false;
static TickType_t shade_until_tick = 0;
static TickType_t shade_cooldown_until = 0;

static uint8_t wind_near_count = 0;
static TickType_t wind_cooldown_until = 0;

static uint8_t quake_kills = 0;
static uint8_t effect_char = 0; // '~' for Wind, '*' for Quake, 0 = none
static TickType_t effect_until_tick = 0;

static bool lawn_dirty = true;
static bool hud_dirty = true;
static bool sunflower_frame_b = false;
static bool zombie_frame_b = false;
static bool peashooter_firing = false;
static TickType_t peashooter_anim_until = 0;

// Forward declarations for state transitions
static void enter_wave_banner(TickType_t now);
static void enter_end_state(bool won, TickType_t now);

// ---------------- Utility & Sprite Helpers ----------------

static bool time_reached(TickType_t now, TickType_t target) {
    return static_cast<int32_t>(now - target) >= 0;
}

static void set_sprite(uint8_t slot, const uint8_t pattern[8]) {
    lcd_load_custom_char(slot, pattern);
    if (game_state == STATE_PLAYING) lcd_set_cursor(cursor_col, cursor_row);
}

static void load_all_initial_sprites() {
    sunflower_frame_b = false;
    zombie_frame_b = false;
    peashooter_firing = false;
    lcd_load_custom_char(SLOT_PEASHOOTER, SPRITE_PEASHOOTER_A);
    lcd_load_custom_char(SLOT_SUNFLOWER, SPRITE_SUNFLOWER_A);
    lcd_load_custom_char(SLOT_WALLNUT, SPRITE_WALLNUT_INTACT);
    lcd_load_custom_char(SLOT_WALLNUT_CRACKED, SPRITE_WALLNUT_CRACKED);
    lcd_load_custom_char(SLOT_WALKER, SPRITE_WALKER_A);
    lcd_load_custom_char(SLOT_CONEHEAD, SPRITE_CONEHEAD_A);
    lcd_load_custom_char(SLOT_MOWER, SPRITE_MOWER);
    lcd_load_custom_char(SLOT_WEATHER, SPRITE_SUN);
}

static void set_peashooter_firing(bool firing) {
    peashooter_firing = firing;
    set_sprite(SLOT_PEASHOOTER, firing ? SPRITE_PEASHOOTER_B : SPRITE_PEASHOOTER_A);
}

static void toggle_sunflower_frame() {
    sunflower_frame_b = !sunflower_frame_b;
    set_sprite(SLOT_SUNFLOWER, sunflower_frame_b ? SPRITE_SUNFLOWER_B : SPRITE_SUNFLOWER_A);
}

static void toggle_zombie_walk_frame() {
    zombie_frame_b = !zombie_frame_b;
    set_sprite(SLOT_WALKER, zombie_frame_b ? SPRITE_WALKER_B : SPRITE_WALKER_A);
    set_sprite(SLOT_CONEHEAD, zombie_frame_b ? SPRITE_CONEHEAD_B : SPRITE_CONEHEAD_A);
}

// ---------------- Entity Helpers ----------------

static uint8_t plant_to_sprite(const Plant &p) {
    if (p.type == PLANT_WALLNUT && p.hp <= WALLNUT_CRACK_HP) {
        return SLOT_WALLNUT_CRACKED;
    }
    return (p.type == PLANT_NONE) ? '.' : static_cast<uint8_t>(p.type - 1);
}

static Zombie *find_zombie_at(uint8_t row, uint8_t col) {
    for (Zombie &z : zombies) {
        if (z.active && z.row == row && z.col == col) return &z;
    }
    return nullptr;
}

static bool has_zombie_ahead(uint8_t row, uint8_t col) {
    for (const Zombie &z : zombies) {
        if (z.active && z.row == row && z.col >= col) return true;
    }
    return false;
}

static bool any_zombie_active() {
    for (const Zombie &z : zombies) {
        if (z.active) return true;
    }
    return false;
}

static void record_zombie_kill(bool play_ready_chime) {
    zombies_killed++;
    if (quake_kills < QUAKE_CHARGE_KILLS) {
        quake_kills++;
        if (quake_kills == QUAKE_CHARGE_KILLS) {
            hud_dirty = true;
            if (play_ready_chime) play_sfx(SFX_QUAKE_READY);
        }
    }
}

static void damage_zombie(Zombie &z, uint8_t dmg, bool play_sound = true) {
    if (z.hp > dmg) {
        z.hp -= dmg;
        if (play_sound) play_sfx(SFX_ZOMBIE_HIT);
    } else {
        z.active = false;
        z.hp = 0;
        if (play_sound) play_sfx(SFX_ZOMBIE_DIE);
        record_zombie_kill(play_sound);
    }
    lawn_dirty = true;
}

static bool try_hit_zombie(uint8_t row, uint8_t col) {
    if (Zombie *hit = find_zombie_at(row, col)) {
        damage_zombie(*hit, 1);
        return true;
    }
    return false;
}

static void clear_zombies_at(uint8_t row, uint8_t col) {
    for (Zombie &z : zombies) {
        if (z.active && z.row == row && z.col == col) {
            z.active = false;
            z.hp = 0;
            record_zombie_kill(false);
            lawn_dirty = true;
        }
    }
}

static void spawn_zombie(uint8_t row, uint8_t hp, TickType_t now) {
    for (Zombie &z : zombies) {
        if (!z.active) {
            z = {true, row, ZOMBIE_SPAWN_COL, hp, now, 0};
            lawn_dirty = true;
            return;
        }
    }
}

static void spawn_pea(uint8_t row, uint8_t col, TickType_t now) {
    if (try_hit_zombie(row, col)) return;
    for (Pea &p : peas) {
        if (!p.active) {
            p = {true, row, col, now};
            lawn_dirty = true;
            return;
        }
    }
}

static uint16_t calc_score() {
    uint16_t score = zombies_killed * 2;
    for (uint8_t r = 0; r < GAME_ROWS; r++) {
        if (mowers[r].ready) score += 5;
        for (uint8_t c = PLANT_MIN_COL; c <= PLANT_MAX_COL; c++) {
            if (lawn[r][c].type != PLANT_NONE) score++;
        }
    }
    return score;
}

// ---------------- Economy & Player Actions ----------------

static void add_sun() {
    if (sun_count < MAX_SUN) {
        sun_count++;
        hud_dirty = true;
        play_sfx(SFX_SUN);
    }
}

static void cycle_plant(int delta) {
    int idx = (static_cast<int>(selected_plant) - 1 + delta + 3) % 3;
    selected_plant = static_cast<PlantType>(idx + 1);
    hud_dirty = true;
    play_sfx(SFX_SWITCH);
}

static void try_plant(TickType_t now) {
    Plant &slot = lawn[cursor_row][cursor_col];
    uint8_t cost = PLANT_COSTS[selected_plant];

    if (slot.type != PLANT_NONE || sun_count < cost || find_zombie_at(cursor_row, cursor_col) != nullptr) {
        play_sfx(SFX_ERROR);
        return;
    }

    sun_count -= cost;
    slot = {selected_plant, PLANT_HP[selected_plant], now};
    lawn_dirty = true;
    hud_dirty = true;
    play_sfx(SFX_PLANT);
}

static void try_shovel() {
    Plant &slot = lawn[cursor_row][cursor_col];
    if (slot.type == PLANT_NONE) {
        play_sfx(SFX_ERROR);
        return;
    }

    slot = {};
    lawn_dirty = true;
    play_sfx(SFX_SHOVEL);
}

// ---------------- Sensor Powers ----------------

static void trigger_effect(uint8_t ch, TickType_t duration, TickType_t now) {
    effect_char = ch;
    effect_until_tick = now + duration;
    lawn_dirty = true;
    hud_dirty = true;
}

static void update_sensors(TickType_t now) {
    // Clear expired wind/quake visual flash.
    if (effect_char != 0 && time_reached(now, effect_until_tick)) {
        effect_char = 0;
        lawn_dirty = true;
        hud_dirty = true;
    }

    // 1. IMU -> Cherry Quake (sideways nudge when charged).
    if (imu_was_nudged()) {
        if (quake_kills >= QUAKE_CHARGE_KILLS && any_zombie_active()) {
            quake_kills = 0;
            for (Zombie &z : zombies) {
                if (!z.active) continue;
                damage_zombie(z, QUAKE_DAMAGE, false);
                if (z.active) {
                    z.stun_until_tick = now + QUAKE_STUN_DURATION;
                }
            }
            trigger_effect('*', QUAKE_FLASH_DURATION, now);
            play_sfx(SFX_QUAKE);
            ESP_LOGI(TAG, "QUAKE INITIATED!");
        } else {
            ESP_LOGI(TAG, "Quake NOT initiated (kills=%u/%u, zombies=%d)",
                     quake_kills, QUAKE_CHARGE_KILLS, any_zombie_active() ? 1 : 0);
        }
    }

    // Poll Photoresistor & Ultrasonic at 100 ms cadence.
    if (now - last_sensor_poll_tick < SENSOR_POLL_INTERVAL) return;
    last_sensor_poll_tick = now;

    // 2. Photoresistor -> Solar Boost & timed Cloud Shade (with cooldown).
    LightState light = photoresistor_get_state();
    if (shade_active) {
        if (light != LIGHT_SHADE || time_reached(now, shade_until_tick)) {
            shade_active = false;
            shade_cooldown_until = now + SHADE_COOLDOWN;
            set_sprite(SLOT_WEATHER, SPRITE_SUN);
            hud_dirty = true;
        }
    } else if (light == LIGHT_SHADE && time_reached(now, shade_cooldown_until)) {
        shade_active = true;
        solar_boost = false;
        shade_until_tick = now + SHADE_MAX_DURATION;
        set_sprite(SLOT_WEATHER, SPRITE_CLOUD);
        hud_dirty = true;
        play_sfx(SFX_SHADE_ON);
    } else {
        solar_boost = (light == LIGHT_BOOST);
    }

    // 3. Ultrasonic -> Blover Wind Gust (2 close readings < 15 cm, with cooldown).
    float dist_cm = 0.0f;
    if (ultrasonic_get_distance_cm(dist_cm) && dist_cm < WIND_TRIGGER_CM) {
        if (wind_near_count < WIND_CONFIRM_SAMPLES) wind_near_count++;
    } else {
        wind_near_count = 0;
    }

    if (wind_near_count >= WIND_CONFIRM_SAMPLES &&
        time_reached(now, wind_cooldown_until) &&
        any_zombie_active()) {
        wind_near_count = 0;
        wind_cooldown_until = now + WIND_COOLDOWN;

        for (Zombie &z : zombies) {
            if (!z.active) continue;
            uint8_t pushed = z.col + WIND_PUSH_TILES;
            z.col = (pushed > ZOMBIE_SPAWN_COL) ? ZOMBIE_SPAWN_COL : pushed;
        }

        trigger_effect('~', WIND_FLASH_DURATION, now);
        play_sfx(SFX_WIND);
    }
}

// ---------------- Gameplay Updates ----------------

static void update_plants(TickType_t now) {
    TickType_t passive_interval = solar_boost ? (PASSIVE_SUN_INTERVAL / 2) : PASSIVE_SUN_INTERVAL;
    TickType_t sunflower_interval = solar_boost ? (SUNFLOWER_SUN_INTERVAL / 2) : SUNFLOWER_SUN_INTERVAL;

    if (shade_active) {
        last_passive_sun_tick += GAME_TICK_INTERVAL;
    } else if (now - last_passive_sun_tick >= passive_interval) {
        last_passive_sun_tick = now;
        add_sun();
    }

    for (uint8_t r = 0; r < GAME_ROWS; r++) {
        for (uint8_t c = PLANT_MIN_COL; c <= PLANT_MAX_COL; c++) {
            Plant &p = lawn[r][c];
            if (p.type == PLANT_SUNFLOWER) {
                if (shade_active) {
                    p.last_action_tick += GAME_TICK_INTERVAL;
                } else if (now - p.last_action_tick >= sunflower_interval) {
                    p.last_action_tick = now;
                    add_sun();
                }
            } else if (p.type == PLANT_PEASHOOTER &&
                       (now - p.last_action_tick >= PEASHOOTER_FIRE_INTERVAL) &&
                       has_zombie_ahead(r, c)) {
                p.last_action_tick = now;
                spawn_pea(r, c + 1, now);
                set_peashooter_firing(true);
                peashooter_anim_until = now + PEASHOOTER_ANIM_DURATION;
            }
        }
    }

    if (peashooter_firing && time_reached(now, peashooter_anim_until)) {
        set_peashooter_firing(false);
    }
}

static void update_peas(TickType_t now) {
    for (Pea &p : peas) {
        if (!p.active || (now - p.last_move_tick < PEA_MOVE_INTERVAL)) continue;

        p.last_move_tick = now;
        lawn_dirty = true;

        if (try_hit_zombie(p.row, p.col) || ++p.col >= LAWN_COLS || try_hit_zombie(p.row, p.col)) {
            p.active = false;
        }
    }
}

static void update_mowers(TickType_t now) {
    for (uint8_t r = 0; r < GAME_ROWS; r++) {
        Mower &m = mowers[r];
        if (!m.active || (now - m.last_step_tick < MOWER_STEP_INTERVAL)) continue;

        m.last_step_tick = now;
        clear_zombies_at(r, m.col);
        m.col++;

        if (m.col >= LAWN_COLS) {
            m.active = false;
        } else {
            clear_zombies_at(r, m.col);
        }
        lawn_dirty = true;
    }
}

static void update_zombies(TickType_t now) {
    bool any_stepped = false;
    TickType_t move_interval = pdMS_TO_TICKS(WAVES[current_wave - 1].move_ms);
    if (shade_active) move_interval *= 2; // 50% slower in Cloud Shade

    for (Zombie &z : zombies) {
        if (!z.active) continue;
        if (z.stun_until_tick != 0 && !time_reached(now, z.stun_until_tick)) continue;

        // Chew a plant on the zombie's tile (if pushed back onto one) or immediately ahead.
        int chew_col = -1;
        if (z.col > MOWER_COL && lawn[z.row][z.col].type != PLANT_NONE) {
            chew_col = z.col;
        } else if (z.col > PLANT_MIN_COL && lawn[z.row][z.col - 1].type != PLANT_NONE) {
            chew_col = z.col - 1;
        }

        if (chew_col >= 0) {
            if (now - z.last_action_tick >= ZOMBIE_BITE_INTERVAL) {
                z.last_action_tick = now;
                Plant &target = lawn[z.row][chew_col];
                if (target.hp > 1) {
                    target.hp--;
                } else {
                    target = {};
                    play_sfx(SFX_PLANT_EATEN);
                }
                lawn_dirty = true;
            }
            continue;
        }

        // Advance left along the lane.
        if (now - z.last_action_tick >= move_interval) {
            z.last_action_tick = now;
            if (z.col > MOWER_COL) {
                z.col--;
                any_stepped = true;
                lawn_dirty = true;
            }

            if (z.col == MOWER_COL) {
                Mower &m = mowers[z.row];
                if (m.ready) {
                    m.ready = false;
                    m.active = true;
                    m.col = MOWER_COL;
                    m.last_step_tick = now;
                    clear_zombies_at(z.row, MOWER_COL);
                    play_sfx(SFX_MOWER);
                } else if (m.active) {
                    clear_zombies_at(z.row, MOWER_COL);
                } else {
                    enter_end_state(false, now);
                    return;
                }
            }
        }
    }

    if (any_stepped) {
        toggle_zombie_walk_frame();
    }
}

static void update_waves(TickType_t now) {
    const WaveConfig &cfg = WAVES[current_wave - 1];

    if (wave_spawned < cfg.zombie_count) {
        if (now - last_spawn_tick >= pdMS_TO_TICKS(cfg.spawn_ms)) {
            last_spawn_tick = now;
            uint8_t row = (wave_spawned + current_wave - 1) % GAME_ROWS;
            bool is_cone = (cfg.conehead_every > 0) && (((wave_spawned + 1) % cfg.conehead_every) == 0);
            wave_spawned++;
            spawn_zombie(row, is_cone ? HP_CONEHEAD : HP_WALKER, now);
        }
        return;
    }

    if (!any_zombie_active() && !mowers[0].active && !mowers[1].active) {
        if (current_wave < TOTAL_WAVES) {
            current_wave++;
            wave_spawned = 0;
            enter_wave_banner(now);
        } else {
            enter_end_state(true, now);
        }
    }
}

// ---------------- Rendering ----------------

static void draw_start_screen() {
    lcd_set_cursor_visible(false);
    lcd_clear();
    lcd_set_cursor(0, 0);
    lcd_data(SLOT_PEASHOOTER);
    lcd_print("   PvZ MINI   ");
    lcd_data(SLOT_WALKER);
    lcd_set_cursor(1, 1);
    lcd_print("Press to Start");
}

static void draw_static_divider() {
    lcd_set_cursor(DIVIDER_COL, 0);
    lcd_data('|');
    lcd_set_cursor(DIVIDER_COL, 1);
    lcd_data('|');
}

static void draw_lawn() {
    uint8_t row_buf[LAWN_COLS];

    for (uint8_t r = 0; r < GAME_ROWS; r++) {
        std::memset(row_buf, '.', LAWN_COLS);
        if (effect_char != 0) {
            for (uint8_t c = 1; c < LAWN_COLS; c++) {
                if (((c + r) & 1) == 0) row_buf[c] = effect_char;
            }
        }
        if (mowers[r].ready) row_buf[MOWER_COL] = SLOT_MOWER;

        for (uint8_t c = PLANT_MIN_COL; c <= PLANT_MAX_COL; c++) {
            if (lawn[r][c].type != PLANT_NONE) row_buf[c] = plant_to_sprite(lawn[r][c]);
        }
        for (const Pea &p : peas) {
            if (p.active && p.row == r && p.col < LAWN_COLS) row_buf[p.col] = PEA_CHAR;
        }
        for (const Zombie &z : zombies) {
            if (z.active && z.row == r && z.col < LAWN_COLS) {
                row_buf[z.col] = (z.hp > HP_WALKER) ? SLOT_CONEHEAD : SLOT_WALKER;
            }
        }
        if (mowers[r].active && mowers[r].col < LAWN_COLS) {
            row_buf[mowers[r].col] = SLOT_MOWER;
        }

        lcd_set_cursor(0, r);
        for (uint8_t c = 0; c < LAWN_COLS; c++) lcd_data(row_buf[c]);
    }

    lcd_set_cursor(cursor_col, cursor_row);
}

static void draw_hud() {
    uint8_t status = ' ';
    if (effect_char != 0) {
        status = effect_char;
    } else if (quake_kills >= QUAKE_CHARGE_KILLS) {
        status = '!';
    }

    lcd_set_cursor(13, 0);
    lcd_data(SLOT_WEATHER);
    lcd_data('0' + sun_count);
    lcd_data(selected_plant - 1);

    lcd_set_cursor(13, 1);
    lcd_data('W');
    lcd_data('0' + current_wave);
    lcd_data(status);

    lcd_set_cursor(cursor_col, cursor_row);
}

// ---------------- Input & State Flow ----------------

static void handle_playing_input(JoyActions joy, TickType_t now) {
    uint8_t old_r = cursor_row, old_c = cursor_col;

    if (joy == JOY_LEFT  && cursor_col > PLANT_MIN_COL) cursor_col--;
    if (joy == JOY_RIGHT && cursor_col < PLANT_MAX_COL) cursor_col++;
    if (joy == JOY_UP    && cursor_row > 0)             cursor_row--;
    if (joy == JOY_DOWN  && cursor_row < GAME_ROWS - 1) cursor_row++;

    if (cursor_row != old_r || cursor_col != old_c) lcd_set_cursor(cursor_col, cursor_row);
    if (joy == JOY_PRESS) try_plant(now);

    if (button_was_pressed(BTN_PREV))   cycle_plant(-1);
    if (button_was_pressed(BTN_NEXT))   cycle_plant(+1);
    if (button_was_pressed(BTN_SHOVEL)) try_shovel();
}

static void show_gameplay_screen() {
    for (int i = 0; i < buttons_count; i++) button_was_pressed(i);
    imu_was_nudged();

    lcd_clear();
    draw_static_divider();
    draw_lawn();
    draw_hud();
    lawn_dirty = hud_dirty = false;
    lcd_set_cursor_visible(true);
}

static void enter_wave_banner(TickType_t now) {
    game_state = STATE_WAVE_BANNER;
    banner_until_tick = now + WAVE_BANNER_DURATION;
    std::memset(peas, 0, sizeof(peas));
    effect_char = 0;

    lcd_set_cursor_visible(false);
    lcd_clear();

    if (current_wave == TOTAL_WAVES) {
        lcd_set_cursor(2, 0);
        lcd_print("FINAL WAVE!");
    } else {
        char line[17];
        std::snprintf(line, sizeof(line), "    WAVE %u!", current_wave);
        lcd_set_cursor(0, 0);
        lcd_print(line);
    }
    lcd_set_cursor(2, 1);
    lcd_print("Get Ready...");

    play_sfx(SFX_WAVE);
}

static void resume_after_banner(TickType_t now) {
    game_state = STATE_PLAYING;
    last_spawn_tick = now;
    last_passive_sun_tick = now;
    show_gameplay_screen();
}

static void enter_end_state(bool won, TickType_t now) {
    game_state = won ? STATE_WIN : STATE_GAME_OVER;
    end_lockout_until = now + END_RESTART_LOCKOUT;

    lcd_set_cursor_visible(false);
    lcd_clear();

    char line[32];
    uint16_t score = calc_score();
    if (score > 999) score = 999;

    if (won) {
        lcd_set_cursor(1, 0);
        lcd_print("LAWN DEFENDED!");
        std::snprintf(line, sizeof(line), "SCR:%-3u [JOY_SW]", static_cast<unsigned>(score));
        play_sfx(SFX_WIN);
    } else {
        lcd_set_cursor(1, 0);
        lcd_print("BRAINS EATEN!");
        std::snprintf(line, sizeof(line), "W%u S:%-3u[JOY_SW]",
                      static_cast<unsigned>(current_wave), static_cast<unsigned>(score));
        play_sfx(SFX_GAME_OVER);
    }

    line[GAME_COLS] = '\0';
    lcd_set_cursor(0, 1);
    lcd_print(line);
}

static void start_game(TickType_t now) {
    game_state = STATE_PLAYING;
    std::memset(lawn, 0, sizeof(lawn));
    std::memset(zombies, 0, sizeof(zombies));
    std::memset(peas, 0, sizeof(peas));

    for (uint8_t r = 0; r < GAME_ROWS; r++) {
        mowers[r] = {true, false, MOWER_COL, 0};
    }

    cursor_row = 0;
    cursor_col = PLANT_MIN_COL;
    selected_plant = PLANT_PEASHOOTER;
    sun_count = START_SUN;
    current_wave = 1;
    wave_spawned = 0;
    zombies_killed = 0;

    last_passive_sun_tick = now;
    last_spawn_tick = now;
    last_sensor_poll_tick = now;

    shade_active = false;
    solar_boost = false;
    shade_until_tick = 0;
    shade_cooldown_until = now;
    wind_near_count = 0;
    wind_cooldown_until = now;
    quake_kills = 0;
    effect_char = 0;
    effect_until_tick = 0;

    load_all_initial_sprites();
    show_gameplay_screen();
    play_sfx(SFX_START);
}

static void enter_start_screen() {
    load_all_initial_sprites();
    game_state = STATE_START;
    draw_start_screen();
}

// ---------------- Public API ----------------

void game_init() {
    enter_start_screen();

    xTaskCreatePinnedToCore(game_task, "GameTask", 4096, nullptr, 5, nullptr, 1);
    ESP_LOGI(TAG, "Game initialized");
}

void game_task(void *pvParameter) {
    (void)pvParameter;
    ESP_LOGI(TAG, "[CORE %d] Game task started", xPortGetCoreID());

    bool start_anim_b = false;
    TickType_t last_start_anim_tick = xTaskGetTickCount();
    TickType_t last_sunflower_anim_tick = last_start_anim_tick;

    while (true) {
        TickType_t now = xTaskGetTickCount();
        buzzer_update();

        JoyActions joy = JOY_CENTER;
        joystick_action(joy);

        if (game_state == STATE_START) {
            if (now - last_start_anim_tick >= ANIM_INTERVAL) {
                last_start_anim_tick = now;
                start_anim_b = !start_anim_b;
                set_peashooter_firing(start_anim_b);
                toggle_zombie_walk_frame();
            }
            if (joy == JOY_PRESS) {
                start_game(now);
                last_sunflower_anim_tick = now;
            }
        } else if (game_state == STATE_WAVE_BANNER) {
            if (time_reached(now, banner_until_tick)) {
                resume_after_banner(now);
            }
        } else if (game_state == STATE_PLAYING) {
            handle_playing_input(joy, now);
            update_sensors(now);
            update_plants(now);
            update_peas(now);
            update_mowers(now);
            update_zombies(now);
            if (game_state == STATE_PLAYING) {
                update_waves(now);
            }

            if (game_state == STATE_PLAYING) {
                if (now - last_sunflower_anim_tick >= pdMS_TO_TICKS(800)) {
                    last_sunflower_anim_tick = now;
                    toggle_sunflower_frame();
                }
                if (lawn_dirty) { draw_lawn(); lawn_dirty = false; }
                if (hud_dirty)  { draw_hud();  hud_dirty = false;  }
            }
        } else if (game_state == STATE_WIN || game_state == STATE_GAME_OVER) {
            if (joy == JOY_PRESS && time_reached(now, end_lockout_until)) {
                enter_start_screen();
                start_anim_b = false;
                last_start_anim_tick = now;
                play_sfx(SFX_SWITCH);
            }
        }

        vTaskDelay(GAME_TICK_INTERVAL);
    }
}
