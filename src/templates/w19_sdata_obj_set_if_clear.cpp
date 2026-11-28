// Family template: p = D_@A0@ (small-data pointer); if (!*(s32*)(p+@N0@)) *(s32*)(p+@N1@) = 1. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@(void) {
    u8* p = D_@A0@;
    if (*(s32*)(p + @N0@) == 0) *(s32*)(p + @N1@) = 1;
}
