#ifndef JOYSTICK_H
#define JOYSTICK_H

#include "pinout.h"

enum JoyActions {
    JOY_CENTER,
    JOY_UP,
    JOY_DOWN,
    JOY_LEFT,
    JOY_RIGHT,
    JOY_PRESS
};

inline const uint32_t JOYSTICK_INTERVAL_MS = 150;
inline const uint32_t JOY_DEBOUNCE_INTERVAL_MS = 30;

//neutral position
inline const int xCenter = 2000;
inline const int yCenter = 2300;

//dead zones
inline const int xDeadZone = 300;
inline const int yDeadZone = 200;

//functions

void initJoystick();
void joystickAction(JoyActions &currentState);

#endif
