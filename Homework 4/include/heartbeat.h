#ifndef HEARTBEAT_H
#define HEARTBEAT_H 

#include "pinConfig.h"

inline const unsigned long builtInBlinkInterval = 500;

void updateHeartbeat(unsigned long currentTime);

#endif
