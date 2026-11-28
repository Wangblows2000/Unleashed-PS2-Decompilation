// Family template: four stores into the 8-byte entry a of the table at *(self+0x60): bytes at +5, +6, +7 and a word at +0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, u8 b, s32 c, u8 d, u8 e) {
    *(u8*)(*(s32*)(self + @N0@) + a * 8 + 5) = b;
    *(s32*)(*(s32*)(self + @N0@) + a * 8) = c;
    *(u8*)(*(s32*)(self + @N0@) + a * 8 + 6) = d;
    *(u8*)(*(s32*)(self + @N0@) + a * 8 + 7) = e;
}
