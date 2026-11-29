#include "common.h"
extern "C" f32 func_00516C70(s32 a);
extern "C" s32 func_005160C0(void* t, s32 a, f32 x);
extern "C" s32 func_00516560(void* t, s32 a, f32 x) {
    if (x == 0.0f) return 0;
    return func_005160C0(t, a, x * func_00516C70(a));
}
