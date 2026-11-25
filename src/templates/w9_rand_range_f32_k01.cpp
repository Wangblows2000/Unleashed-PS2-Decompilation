// Family template (variant of w9_rand_range_f32 with 0.1f, a .lit4 literal): f32 random value: lo + (0.1f + (hi - lo)) * (f32)func_@A0@() / 2147483648.0f, where func_@A0@
// returns an int (rand-like; UNKNOWN). Static helper duplicated per translation unit.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@();
extern "C" f32 func_@SELF@(f32 lo, f32 hi) {
    return lo + (0.1f + (hi - lo)) * (f32)func_@A0@() / 2147483648.0f;
}
