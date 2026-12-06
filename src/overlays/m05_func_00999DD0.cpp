#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
struct S {
    u8 p0[0xE8]; void* wE8; u8 p1[0x4B0 - 0xEC]; u8 u4B0[0x20]; u8 u4D0[0x5CC - 0x4D0]; s32 w5CC;
    u8 p2[0x670 - 0x5D0]; s32 w670; s32 w674;
    bool a() const { return w670 != 0; }
    bool b() const { return w674 != 0; }
};
extern "C" void func_001FA090(Mtx*, f32, f32, f32);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9720(void*, void*, u32, s32, s32);
extern "C" void BossEggLancerNapalm_vfunc05_LANCER(S* s) {
    if (!s->a() || !s->b()) return;
    if (!s->w5CC) {
        Mtx m(s->u4D0);
        func_001FA090(&m, 1.0f, 1.0f, 3.0f);
        func_000D9530(s->u4B0);
        func_000D9720(&m, s->wE8, 0x80000000, 0, 1);
    }
}
