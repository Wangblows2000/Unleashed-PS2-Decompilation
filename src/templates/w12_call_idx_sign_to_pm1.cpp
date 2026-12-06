// Family template: `if (func_@A0@(a, n) >= 0) return 1; return -1;` with n = (s16)N0 (e.g. -2: a Squirrel stack index). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* a, s32 n);
extern "C" s32 func_@SELF@(void* a) {
    if (func_@A0@(a, (s16)@N0@) >= 0) return 1;
    return -1;
}
