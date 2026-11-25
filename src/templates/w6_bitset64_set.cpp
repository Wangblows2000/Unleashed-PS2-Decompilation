// Family template: sets or clears bit `pos` in an array of 64-bit words and returns `this`
// (bitset<N>::set(pos, val)-like; TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u64* func_@SELF@(u64* self, u32 pos, s32 val) {
    u32 i = pos >> 6;
    u64 m = (u64)1 << (pos & 63);
    if (val) {
        self[i] |= m;
    } else {
        self[i] &= ~m;
    }
    return self;
}
