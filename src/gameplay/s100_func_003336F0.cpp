#include "common.h"
extern "C" s32 D_0087F7B0[];
extern "C" s32 func_0010D300(void*);
extern "C" s32 func_0010D340(void*);
extern "C" s32 func_00336510(void*);
extern "C" f32 func_00332690(void*);
extern "C" f32 func_00333270(void*);
static inline f32 thr() {
    f32 b = 0.0f;
    switch (D_0087F7B0[0]) {
    case 0x3A: b = 300.0f; break;
    case 0x46: b = 300.0f; break;
    case 0x4C: b = 300.0f; break;
    case 0x57: b = 420.0f; break;
    case 0x58: b = 450.0f; break;
    }
    return b;
}
extern "C" s32 func_003336F0(void* self) {
    if (func_0010D340(D_0087F7B0)) return func_00336510(self);
    f32 a = func_00332690(self);
    f32 b;
    if (func_0010D300(D_0087F7B0)) b = thr();
    else b = func_00333270(self);
    if (a < b) return 1;
    return 0;
}
