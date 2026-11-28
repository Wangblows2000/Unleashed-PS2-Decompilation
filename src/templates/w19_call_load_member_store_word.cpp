// Family template: func_@A0@(*(s32*)(self+@N0@)); *(s32*)(self+@N1@) = 0x40000000 (2.0f). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(*(s32*)(self + @N0@));
    *(f32*)(self + @N1@) = 2.0f;
}
