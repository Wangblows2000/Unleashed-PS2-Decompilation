#include "common.h"
struct T { u8 p0[0x4B0]; u8 unk4B0[0x20]; u8 unk4D0[0x594 - 0x4D0]; void* unk594; u8 p1[0x994 - 0x598]; u8 unk994[4]; };
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9BE0(void* a, void* b, void* c, void* d, u32 e, s32 f, s32 g);
extern "C" void BossDarkGaiaSecond_vfunc05_GAIA_2ND(T* s) {
    if (s->unk594) {
        func_000D9530(s->unk4B0);
        func_000D9BE0(s->unk4D0, s->unk594, s->unk594, s->unk994, 0x80000000, 0, 1);
    }
}
