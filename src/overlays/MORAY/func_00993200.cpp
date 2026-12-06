#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern u8 D_0086CAC8[];
extern u8 D_007C2DD0[];
extern "C" u8* CVector_Construct_MORAY(u8* s) {
    *(void**)(s + 0xC) = D_0086CAC8;
    func_001F9760(s, D_007C2DD0);
    *(void**)(s + 0x1C) = D_0086CAC8;
    func_001F9760(s + 0x10, D_007C2DD0);
    *(u32*)(s + 0x20) = 0; *(u32*)(s + 0x24) = 0; *(u32*)(s + 0x28) = 0; *(u32*)(s + 0x2C) = 0; *(u32*)(s + 0x30) = 0;
    return s;
}
