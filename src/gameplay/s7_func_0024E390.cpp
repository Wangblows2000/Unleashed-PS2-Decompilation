#include "common.h"
extern "C" int func_0024E390(char* p, f32 dt) {
    int r = 0;
    f32 v = *(f32*)(p + 0x2704) - dt;
    *(f32*)(p + 0x2704) = v;
    if (v <= 0.0f) { *(f32*)(p + 0x2704) = 0.0f; r = 1; }
    return r;
}
