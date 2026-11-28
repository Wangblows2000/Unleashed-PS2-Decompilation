// Family template: ++*(s32*)self; *(f32*)(self+4) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    *(s32*)self = *(s32*)self + 1;
    *(f32*)(self + 4) = x;
}
