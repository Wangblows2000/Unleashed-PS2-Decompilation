#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void* a);
extern "C" void* CVector_Construct65(char* t) {
    char* x = t + 0x10;
    *(void**)(t + 0x4C) = D_0084A2C0;
    func_001F94C0(x + 0x30);
    *(void**)(x + 0x1C) = D_0084A2C0;
    func_001F94C0(x + 0x10);
    *(s32*)t = 0;
    *(s32*)(t + 4) = 0x25;
    return t;
}
/* CVector_Construct65 was func_0038DE20 (address 0x0038DE20); evidence: analysis/naming/names.csv */
