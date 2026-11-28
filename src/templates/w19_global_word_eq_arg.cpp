// Family template: return *(s32*)D_@A0@ == b (global word outside small data). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A0@[];
extern "C" s32 func_@SELF@(void* a, s32 b) {
    return D_@A0@[0] == b;
}
