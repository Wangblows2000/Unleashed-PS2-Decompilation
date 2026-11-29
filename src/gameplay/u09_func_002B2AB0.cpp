#include "common.h"
extern "C" void func_002B2AB0(s32 flag, f32* v, f32* t, f32 x, f32 up, f32 down, f32 dt) {
    if (flag) {
        *t = x;
        *v = *v + up * dt;
    } else if (0.0f < *t) {
        *t = *t - dt;
        *v = *v + up * dt;
    } else {
        *v = *v - down * dt;
    }
    f32 c = *v;
    c = (1.0f < c) ? 1.0f : c;
    c = (0.0f > c) ? 0.0f : c;
    *v = c;
}
