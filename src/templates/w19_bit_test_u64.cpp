// Family template: return (((u64*)self)[i >> 6] >> ... & (1 << (i & 63))) != 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u64* self, u32 i) {
    return (self[i >> 6] & ((u64)1 << (i & 0x3F))) != 0;
}
