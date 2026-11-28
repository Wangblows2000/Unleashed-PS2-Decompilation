// Family template: init block with 1.0f at +4, zeros at +8/+C, flag byte at +10, 1.0f at +14, zero at +18. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(f32*)(self + 4) = 1.0f;
    *(s32*)(self + 8) = 0;
    *(s32*)(self + 0xC) = 0;
    *(u8*)(self + 0x10) = 0;
    *(f32*)(self + 0x14) = 1.0f;
    *(s32*)(self + 0x18) = 0;
}
