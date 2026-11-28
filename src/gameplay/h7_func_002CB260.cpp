#include "common.h"
extern "C" s32 func_002C8350(u8* a0);
extern "C" void func_002CB260(u8* a0) {
    u8* s0 = *(u8**)(a0 + 0x20);
    s8 r = (s8)func_002C8350(s0);
    if (r >= 2) {
        u8* p = *(u8**)s0;
        *(u16*)(p + 4) = *(u16*)(p + 4) | 4;
    }
}
