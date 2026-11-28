// Family template: compare two u64 arrays of two elements; return 1 if equal else 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u64* a, u64* b) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}
