#include "common.h"
extern "C" f32 D_00870108, D_00870100;
extern "C" void func_001F9A20(f32* p, f32 t) {
    f32 v = *p;
    if (v - t > D_00870108) *p = v - D_00870100;
    else if (t - v > D_00870108) *p = v + D_00870100;
}
