// Family template: initialises a 16-byte object with vptr D_@A0@ at +0xC and x = y = z = src->f@N0@ (constructor
// of a polymorphic 3-float class, written as a plain function). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void func_@SELF@(f32* self, u8* src) {
    f32 v = *(f32*)(src + @N0@);
    *(void**)(self + 3) = D_@A0@;
    self[0] = v;
    self[1] = v;
    self[2] = v;
}
