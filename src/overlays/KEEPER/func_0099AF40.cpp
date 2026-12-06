#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern u8 D_0086FC70[];
extern u8 D_007C2DD0[];
extern "C" u8* CVector_Construct2_KEEPER(u8* s) {
    *(s32*)(s + 0) = 0;
    *(s32*)(s + 4) = 0;
    *(s32*)(s + 8) = 0;
    *(s32*)(s + 0xC) = 0;
    *(void**)(s + 0x1C) = D_0086FC70;
    func_001F9760(s + 0x10, D_007C2DD0);
    *(void**)(s + 0x2C) = D_0086FC70;
    func_001F9760(s + 0x20, D_007C2DD0);
    return s;
}
