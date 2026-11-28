// Family template: if (a && a+0x10 && a+0x20) *(u32*)(a+N0) = &D;  (first arg unused). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void func_@SELF@(void* unused, u8* a) {
    if (a) {
        if (a + 0x10) {
            if (a + 0x20) {
                *(u32*)(a + @N0@) = (u32)D_@A0@;
            }
        }
    }
}
