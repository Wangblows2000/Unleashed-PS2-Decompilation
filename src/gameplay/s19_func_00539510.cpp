#include "common.h"
extern "C" s32 func_006863B0(s64);
extern "C" s32 func_00688A58(s32, s32);
extern "C" s32 func_00539510(u32 a) {
    u64 x = a;
    if ((s64)x > 0) return func_006863B0(x);
    s32 r = func_006863B0((x >> 1) | (x & 1));
    return func_00688A58(r, r);
}
