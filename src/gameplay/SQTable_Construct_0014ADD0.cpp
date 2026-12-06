#include "common.h"
extern "C" u8 D_0084B1E0[];
extern "C" u8 D_0084B1B0[];
extern "C" u8 D_0084B0A0[];
extern "C" u8 D_0084B200[];
extern "C" void func_0014B080(void* t, s32 cap);
extern "C" void func_00149E70(void* a, void* b);
struct T38 { void* vt; u32 f4; u32 f8; u32 fC; u32 f10; u8* owner; u32 f18; char pad[0x8]; u32 f24; u32 f28; };
extern "C" T38* SQTable_Construct(T38* t, u8* owner, s32 n) {
    *(void**)t = D_0084B1E0;
    t->f4 = 0;
    t->f8 = 0;
    *(void**)t = D_0084B0A0;
    *(void**)t = D_0084B1B0;
    *(void**)t = D_0084B200;
    s32 cap;
    for (cap = 4; n > cap; cap <<= 1) {}
    func_0014B080(t, cap);
    t->f28 = 0;
    t->f18 = 0;
    t->fC = 0;
    t->f10 = 0;
    t->owner = owner;
    func_00149E70(owner + 0x3C, t);
    return t;
}
/* SQTable_Construct was func_0014ADD0 (address 0x0014ADD0); evidence: analysis/naming/names.csv */
