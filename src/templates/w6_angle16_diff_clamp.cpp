// Family template: signed 16-bit angle difference (b - a) wrapped to [-0x8000, 0x7FFF] and clamped to
// [-lim, lim]. The first argument (this) is unused. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, s32 a, s32 b, s32 lim) {
    s32 d = (u16)(b - a);
    if (d & 0x8000) {
        d -= 0x10000;
        if (d < -lim) {
            d = -lim;
        }
    } else if (d > lim) {
        d = lim;
    }
    return d;
}
