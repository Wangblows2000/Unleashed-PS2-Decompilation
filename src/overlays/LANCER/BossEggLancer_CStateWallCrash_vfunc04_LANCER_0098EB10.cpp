#include "common.h"
struct U { u8 p0[0x994]; s32 unk994; u8 p1[0x9F4 - 0x998]; s32 unk9F4; u8 p2[0xAF4 - 0x9F8]; f32 unkAF4; };
struct T { u8 p0[0x5C]; f32 unk5C; s32 unk60; s32 unk64; };
extern "C" U* func_00164070(T* s);
extern "C" void BossEggLancer_CStateWallCrash_vfunc04_LANCER(T* s) {
    U* u = func_00164070(s);
    s->unk60 = u->unk994;
    u->unk9F4 = 0;
    s->unk5C = u->unkAF4;
    s->unk64 = 0;
}
