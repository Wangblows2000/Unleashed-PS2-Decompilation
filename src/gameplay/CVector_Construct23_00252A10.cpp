#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" u8 D_0084A2C0[];
struct S252A10 { s32 f0; s32 arr[4]; s32 f14; s32 f18; };
extern "C" S252A10* CVector_Construct23(S252A10* s) {
    *(void**)((char*)s + 0x2C) = D_0084A2C0;
    func_001F94C0((char*)s + 0x20);
    for (s32 i = 0; i < 4; i++) s->arr[i] = -1;
    s->f14 = -1;
    s->f18 = 0;
    s->f0 = 0;
    return s;
}
/* CVector_Construct23 was func_00252A10 (address 0x00252A10); evidence: analysis/naming/names.csv */
