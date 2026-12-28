#pragma once
#include <stdint.h>
extern int from_ov;
extern uint32_t player;
#define FROM_OVERLAY() from_ov
#define PLAYER ((uint32_t)(uintptr_t)&player)
