// Family template: *(f32*)(self+@N0@) = b[0]; *(s32*)(self+@N1@) = b[1]. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32* b) {
    *(f32*)(self + @N0@) = *(f32*)b;
    *(s32*)(self + @N1@) = b[1];
}
