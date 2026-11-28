#include "common.h"
extern "C" void func_003EBAF0(u8* a0) {
    u16 a = *(u16*)(a0 + 0x0);
    u16 x = (u16)(*(u16*)(a0 + 0x0) ^ *(u16*)(a0 + 0x2));
    *(u16*)(a0 + 0x4) = (u16)(x & a);
    *(u16*)(a0 + 0x6) = (u16)(x & *(u16*)(a0 + 0x2));
    *(u16*)(a0 + 0x2) = *(u16*)(a0 + 0x0);
}
