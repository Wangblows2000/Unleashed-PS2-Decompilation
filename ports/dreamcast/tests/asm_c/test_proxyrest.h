#pragma once
#include <stdint.h>
extern int from_ov;
extern uint32_t player;
#define FROM_OVERLAY() (from_ov == 1)
#define FROM_OBJECT() (from_ov == 2)
#define PLAYER ((uint32_t)(uintptr_t)&player)
