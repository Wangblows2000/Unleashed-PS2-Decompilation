// Family template: returns 0 when b is null, else calls func_@A0@(a, b) and returns 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" s32 func_@SELF@(void* a, void* b) {
    if (!b) return 0;
    func_@A0@(a, b);
    return 1;
}
