// Family template: stores 0xFF in the u16 at +0 when b is set, else 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u16* self, s32 b) {
    if (b) *self = 0xFF;
    else *self = 0;
}
