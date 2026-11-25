// Family template: for the object pointed to by the small-data pointer D_@A0@: stores 1 at +@N0@ and the float
// argument at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@(f32 f) {
    u8* o = D_@A0@;
    *(s32*)(o + @N0@) = 1;
    *(f32*)(o + @N1@) = f;
}
