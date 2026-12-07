#ifndef SPRITES_H
#define SPRITES_H

#include <cstdint>

enum SpriteSlot : uint8_t {
    SLOT_PEASHOOTER = 0,
    SLOT_SUNFLOWER = 1,
    SLOT_WALLNUT = 2,
    SLOT_WALLNUT_CRACKED = 3,
    SLOT_WALKER = 4,
    SLOT_CONEHEAD = 5,
    SLOT_MOWER = 6,
    SLOT_WEATHER = 7
};

inline constexpr uint8_t SPRITE_PEASHOOTER_A[8] = {
    0b01100,
    0b11111,
    0b01100,
    0b00100,
    0b01110,
    0b00100,
    0b00100,
    0b01110
};

inline constexpr uint8_t SPRITE_PEASHOOTER_B[8] = {
    0b01110,
    0b11111,
    0b01110,
    0b00100,
    0b01110,
    0b00100,
    0b00100,
    0b01110
};

inline constexpr uint8_t SPRITE_SUNFLOWER_A[8] = {
    0b01010,
    0b10001,
    0b01010,
    0b00100,
    0b00100,
    0b01110,
    0b00100,
    0b01110
};

inline constexpr uint8_t SPRITE_SUNFLOWER_B[8] = {
    0b00100,
    0b01110,
    0b10101,
    0b01110,
    0b00100,
    0b01110,
    0b00100,
    0b01110
};

inline constexpr uint8_t SPRITE_WALLNUT_INTACT[8] = {
    0b01110,
    0b11111,
    0b10101,
    0b11111,
    0b11111,
    0b11111,
    0b01110,
    0b00000
};

inline constexpr uint8_t SPRITE_WALLNUT_CRACKED[8] = {
    0b01010,
    0b11011,
    0b10001,
    0b11011,
    0b10110,
    0b11111,
    0b01110,
    0b00000
};

inline constexpr uint8_t SPRITE_WALKER_A[8] = {
    0b01110,
    0b01010,
    0b01110,
    0b11100,
    0b00100,
    0b00100,
    0b01010,
    0b10001
};

inline constexpr uint8_t SPRITE_WALKER_B[8] = {
    0b01110,
    0b01010,
    0b01110,
    0b01100,
    0b00100,
    0b00100,
    0b00100,
    0b01010
};

inline constexpr uint8_t SPRITE_CONEHEAD_A[8] = {
    0b00100,
    0b01110,
    0b01010,
    0b11100,
    0b00100,
    0b00100,
    0b01010,
    0b10001
};

inline constexpr uint8_t SPRITE_CONEHEAD_B[8] = {
    0b00100,
    0b01110,
    0b01010,
    0b01100,
    0b00100,
    0b00100,
    0b00100,
    0b01010
};

inline constexpr uint8_t SPRITE_MOWER[8] = {
    0b10000,
    0b01000,
    0b01111,
    0b01111,
    0b01111,
    0b01001,
    0b00000,
    0b00000
};

inline constexpr uint8_t SPRITE_SUN[8] = {
    0b00100,
    0b10101,
    0b01110,
    0b11111,
    0b01110,
    0b10101,
    0b00100,
    0b00000
};

inline constexpr uint8_t SPRITE_CLOUD[8] = {
    0b00000,
    0b00110,
    0b01111,
    0b11111,
    0b11111,
    0b01110,
    0b00000,
    0b00000
};

#endif
