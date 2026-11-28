// Family template: *(s32*)(self+@N0@) = a; return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 a) {
    *(s32*)(self + @N0@) = a;
    return 1;
}
