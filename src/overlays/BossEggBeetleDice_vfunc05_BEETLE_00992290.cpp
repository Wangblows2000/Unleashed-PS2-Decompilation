#include "common.h"
struct S {
    u8 p0[0xE8]; void* wE8; u8 p1[0x4B0 - 0xEC]; u8 u4B0[0x20]; u8 u4D0[0x6A8 - 0x4D0]; s32 w6A8; s32 w6AC;
    u8 p2[0x720 - 0x6B0]; void* w720;
    bool a() const { return w6A8 != 0; }
    bool b() const { return w6AC != 0; }
};
extern "C" void func_00388EE0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9720(void*, void*, u32, s32, s32);
extern "C" void BossEggBeetleDice_vfunc05_BEETLE(S* s) {
    if (!s->a() || !s->b()) return;
    if (s->wE8) {
        func_00388EE0(s->w720);
        func_000D9530(s->u4B0);
        func_000D9720(s->u4D0, s->wE8, 0x80000000, 0, 1);
    }
}
