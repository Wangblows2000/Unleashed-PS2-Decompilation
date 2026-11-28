#include "common.h"
extern "C" s32 func_003EC5A0(u8* a0, f32 f12) {
    if (*(s32*)(a0 + 0x0) != 0) {
        f32 lim = f12 - 2.0f;
        f32 v = *(f32*)(a0 + 0x4);
        if (v > lim) return 1;
    }
    return 0;
}
