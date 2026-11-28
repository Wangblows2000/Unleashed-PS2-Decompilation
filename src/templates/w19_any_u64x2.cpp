// Family template: return 1 if either of two u64 words is non-zero. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u64* a) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (a[i] != 0) return 1;
    }
    return 0;
}
