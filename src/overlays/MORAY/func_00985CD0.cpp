#include "common.h"
extern "C" f32 func_00278FB0(f32);
extern "C" f32 func_001F7E20();
extern "C" f32 func_00985CD0(void* s, f32* p, f32 x, f32 y, f32 c) {
    f32 d = x - y;
    f32 a = func_00278FB0(d);
    f32 t = c * func_001F7E20();
    if (a > 0.0f) {
        *p = *p + t / 10.0f;
        if (*p > t) *p = t;
        if (*p > a) *p = a;
    } else if (a < 0.0f) {
        *p = *p - t / 10.0f;
        if (*p < -t) *p = -t;
        if (*p < a) *p = a;
    } else {
        *p = 0.0f;
    }
    return *p;
}
