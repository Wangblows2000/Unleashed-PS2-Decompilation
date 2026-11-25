// Family template: s16 at +@N0@ = a; s16 at +@N0@+2 = b (field @N1@); word at +@N2@ = 0; f32 at +@N3@ = c.
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s16 a, s16 b, f32 c) {
    *(s16*)(self + @N0@) = a;
    *(s16*)(self + @N1@) = b;
    *(s32*)(self + @N2@) = 0;
    *(f32*)(self + @N3@) = c;
}
