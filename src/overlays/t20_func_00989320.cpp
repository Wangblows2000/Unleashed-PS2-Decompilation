#include "common.h"
extern "C" void func_00989320(void* s, f32* p) {
    f32 v = *p;
    f32 full = 360.0f;
    if (v >= full) {
        *p = *p - 360.0f * (u32)(v / full);
    } else if (v <= -360.0f) {
        *p = 360.0f * (u32)(v / full);
    }
    if (*p > 180.0f) {
        *p = *p - 360.0f;
    } else if (*p < -180.0f) {
        *p = *p + 360.0f;
    }
}
