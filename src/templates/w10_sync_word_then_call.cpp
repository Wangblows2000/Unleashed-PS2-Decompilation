// Family template: if word at +@N0@ != word at +@N1@: copy it (+@N0@ = +@N1@) and call func_@A0@(this).
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* self);
extern "C" void func_@SELF@(u8* self) {
    s32 v = *(s32*)(self + @N1@);
    if (*(s32*)(self + @N0@) != v) {
        *(s32*)(self + @N0@) = v;
        func_@A0@(self);
    }
}
