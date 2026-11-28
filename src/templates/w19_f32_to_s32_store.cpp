// Family template: *(s32*)(self+@N0@) = (s32)x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    *(s32*)(self + @N0@) = (s32)x;
}
