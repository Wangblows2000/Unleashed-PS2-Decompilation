// Family template: e = func_@A0@() (owner); word at e + @N0@ = 0; f32 at e + @N1@ = 1.0f. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@SELF@() {
    u8* e = func_@A0@();
    *(s32*)(e + @N0@) = 0;
    *(f32*)(e + @N1@) = 1.0f;
}
