// Family template: o = func_@A0@(); f = func_@A1@(this); t = this->fN0 - func_@A2@(f); this->fN0 = t; if (t <= 0.0f) *(u16*)(o+N1) |= 1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" f32 func_@A1@(void* self);
extern "C" f32 func_@A2@(f32 a);
extern "C" void func_@SELF@(u8* self) {
    u8* o = func_@A0@();
    f32 t = *(f32*)(self + @N0@) - func_@A2@(func_@A1@(self));
    *(f32*)(self + @N0@) = t;
    if (t <= 0.0f) *(u16*)(o + @N1@) |= 1;
}
