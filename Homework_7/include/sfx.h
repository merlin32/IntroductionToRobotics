#ifndef SFX_H
#define SFX_H

#include <cstddef>

#include "buzzer.h"

inline constexpr Note SFX_START[] = {
    {523, 70}, {659, 70}, {784, 120}
};

inline constexpr Note SFX_SWITCH[] = {
    {880, 25}
};

inline constexpr Note SFX_PLANT[] = {
    {523, 45}, {784, 70}
};

inline constexpr Note SFX_SHOVEL[] = {
    {294, 45}, {220, 65}
};

inline constexpr Note SFX_ERROR[] = {
    {185, 55}, {0, 25}, {155, 75}
};

inline constexpr Note SFX_SUN[] = {
    {1047, 40}, {1319, 65}
};

inline constexpr Note SFX_ZOMBIE_HIT[] = {
    {240, 30}
};

inline constexpr Note SFX_ZOMBIE_DIE[] = {
    {392, 45}, {262, 70}
};

inline constexpr Note SFX_PLANT_EATEN[] = {
    {220, 45}, {165, 70}
};

inline constexpr Note SFX_MOWER[] = {
    {180, 50}, {240, 50}, {320, 60}, {440, 90}
};

inline constexpr Note SFX_WAVE[] = {
    {392, 70}, {523, 70}, {659, 130}
};

inline constexpr Note SFX_WIN[] = {
    {523, 90}, {659, 90}, {784, 90}, {1047, 220}
};

inline constexpr Note SFX_GAME_OVER[] = {
    {392, 120}, {349, 120}, {311, 120}, {262, 260}
};

inline constexpr Note SFX_SHADE_ON[] = {
    {440, 55}, {330, 85}
};

inline constexpr Note SFX_WIND[] = {
    {300, 40}, {520, 45}, {740, 55}, {460, 65}
};

inline constexpr Note SFX_QUAKE_READY[] = {
    {784, 45}, {1047, 75}
};

inline constexpr Note SFX_QUAKE[] = {
    {150, 55}, {210, 45}, {140, 55}, {180, 45}, {130, 95}
};

template <size_t N>
inline void play_sfx(const Note (&sfx)[N]) {
    buzzer_start_melody(sfx, static_cast<int>(N));
}

#endif
