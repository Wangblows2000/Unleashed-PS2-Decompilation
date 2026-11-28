// Family template: stores two floats at +@N0@/+@N1@ then tail-calls func_@A0@(self->@N2@, 0). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 b);
extern "C" void func_@SELF@(u8* self, f32 x, f32 y) {
    *(f32*)(self + @N0@) = x;
    *(f32*)(self + @N1@) = y;
    func_@A0@(*(void**)(self + @N2@), 0);
}
