// Family template: for (i = 0; i < 5; i++) { e[i].a = 0; e[i].b = 0; } *(s32*)(self+@N0@) = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    s32 i;
    for (i = 0; i < 5; i++) {
        *(s32*)(self + i * 8 + @N1@) = 0;
        *(s32*)(self + i * 8 + @N2@) = 0;
    }
    *(s32*)(self + @N0@) = 0;
}
