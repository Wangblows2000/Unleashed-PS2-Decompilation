// Family template: `if (func_@A0@(a, 1, 1) < 0) return -1; return 1;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* a, s32 b, s32 c);
extern "C" s32 func_@SELF@(void* a) {
    if (func_@A0@(a, 1, 1) < 0) return -1;
    return 1;
}
