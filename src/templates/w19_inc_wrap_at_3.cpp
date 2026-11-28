// Family template: return a == 3 ? 3 : a + 1 (second argument). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(void* self, s32 a) {
    if (a != @N0@) a++;
    return a;
}
