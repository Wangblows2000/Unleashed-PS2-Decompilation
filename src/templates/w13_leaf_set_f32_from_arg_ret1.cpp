// Family template: stores *b into the float at +@N0@ and returns 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, f32* b) {
    *(f32*)(self + @N0@) = *b;
    return 1;
}
