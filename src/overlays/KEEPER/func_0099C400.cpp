#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern u8 D_0086FC70[];
extern u8 D_007C2DD0[];
extern "C" u8* CVector_Construct3_KEEPER(u8* s) {
    *(void**)(s + 0xC) = D_0086FC70;
    func_001F9760(s, D_007C2DD0);
    *(void**)(s + 0x1C) = D_0086FC70;
    func_001F9760(s + 0x10, D_007C2DD0);
    *(s32*)(s + 0x20) = 1;
    *(s32*)(s + 0x24) = 0;
    *(s32*)(s + 0x28) = 0;
    *(s32*)(s + 0x2C) = 0;
    *(s32*)(s + 0x30) = 0;
    *(s32*)(s + 0x34) = 0;
    *(s32*)(s + 0x38) = 0;
    *(s32*)(s + 0x3C) = 0;
    *(s32*)(s + 0x40) = 0;
    *(s32*)(s + 0x44) = 0;
    *(s32*)(s + 0x48) = -1;
    *(f32*)(s + 0x4C) = 1.0f;
    *(s32*)(s + 0x50) = 0;
    return s;
}
