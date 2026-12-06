#include "common.h"
struct E { u8 u0[0x6A8]; s32 u6A8; };
struct M { u8 u0[0x994]; s32 u994; u8 p0[0xA34 - 0x998]; s32 uA34; s32 uA38; E* uA3C[4]; u8 p[0xD64 - 0xA4C]; s32 uD64; };
struct O { u8 u0[0x5C]; M* u5C; s32 u60; u8 p[8]; s32 u6C; };
extern "C" M* func_00164070();
extern "C" void func_00992660(E*);
extern "C" void func_00447C80(s32);
extern "C" void func_00447FE0(s32, f32, s32, s32);
extern "C" void BossEggBeetle_CStateDice_vfunc04_BEETLE(O* s) {
    s->u5C = func_00164070();
    s->u6C = s->u5C->u994;
    s->u60 = s->u5C->uA38;
    s->u5C->uA34 = 900;
    s->u5C->uD64 = 0;
    M* m = s->u5C;
    for (s32 i = 0; i < 4; i++) {
        if (m->uA3C[i]->u6A8 != 0) func_00992660(m->uA3C[i]);
    }
    func_00447C80(s->u6C);
    func_00447FE0(s->u6C, 0.0f, 0, 0);
}
