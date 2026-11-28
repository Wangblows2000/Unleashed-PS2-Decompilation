// Family template: `func_@A0@(a, ((s32*)b)[1], b); return 1;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 x, void* b);
extern "C" s32 func_@SELF@(void* a, s32* b) {
    func_@A0@(a, b[1], b);
    return 1;
}
