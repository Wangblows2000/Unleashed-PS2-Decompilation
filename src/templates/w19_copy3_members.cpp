// Family template: *(s32*)(self+@N0@) = *(s32*)(self+@N1@); *(f32*)(self+@N2@) = *(f32*)(self+@N3@);
// *(s32*)(self+@N4@) = *(s32*)(self+@N5@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = *(s32*)(self + @N1@);
    *(f32*)(self + @N2@) = *(f32*)(self + @N3@);
    *(s32*)(self + @N4@) = *(s32*)(self + @N5@);
}
