// Family template (TENTATIVE): owner = func_@A0@(state); owner words +@N0@ = 1, +@N1@ = 1, +@N2@ = 0, +@N3@ = 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* state);
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 1;
    *(u32*)(o + @N1@) = 1;
    *(u32*)(o + @N2@) = 0;
    *(u32*)(o + @N3@) = 0;
}
