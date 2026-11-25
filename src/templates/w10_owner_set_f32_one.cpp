// Family template: func_@A0@()->f32 at +@N0@ = 1.0f (owner getter). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@SELF@() {
    u8* e = func_@A0@();
    *(f32*)(e + @N0@) = 1.0f;
}
