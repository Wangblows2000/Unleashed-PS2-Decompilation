#include "common.h"
extern "C" void func_001F94C0(void*);
extern u8 D_0086DC28[];
extern "C" u8* CVector_Construct2_LANCER(u8* s) {
    *(void**)(s + 0x1C) = D_0086DC28;
    func_001F94C0(s + 0x10);
    *(void**)(s + 0x2C) = D_0086DC28;
    func_001F94C0(s + 0x20);
    *(void**)(s + 0x3C) = D_0086DC28;
    func_001F94C0(s + 0x30);
    *(s32*)(s + 8) = -1;
    *(s32*)(s + 0) = 0;
    *(s32*)(s + 4) = 0;
    return s;
}
