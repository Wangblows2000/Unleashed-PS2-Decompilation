#include "common.h"
extern "C" bool func_002F8DB0(char* p, f32 t, f32* v) {
    if (t > *(f32*)(p + 0x754)) return true;
    f32 y = v[1];
    if (y < -8.0f || 8.0f < y) return true;
    return false;
}
