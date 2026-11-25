// Family template: `if (on) m |= 1; else m &= ~1;` for the 32-bit flags word at this+@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 on) {
    if (on) {
        *(u32*)(self + @N0@) |= 1;
    } else {
        *(u32*)(self + @N0@) &= ~1;
    }
}
