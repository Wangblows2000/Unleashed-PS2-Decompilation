// Family template: stores *b into the small-data word D_@A0@ and returns 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@;
extern "C" s32 func_@SELF@(void* self, u32* b) {
    D_@A0@ = *b;
    return 1;
}
