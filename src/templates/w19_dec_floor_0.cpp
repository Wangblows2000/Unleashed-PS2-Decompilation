// Family template: return a == 0 ? 0 : a - 1 (second argument). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, s32 a) {
    if (a != 0) a--;
    return a;
}
