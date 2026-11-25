// Family template: if the f32 at +@N0@ is negative it becomes 1.0f; word at +@N1@ = 0. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    if (*(f32*)(self + @N0@) < 0.0f) *(f32*)(self + @N0@) = 1.0f;
    *(s32*)(self + @N1@) = 0;
}
