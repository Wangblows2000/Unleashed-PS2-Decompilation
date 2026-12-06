#include "common.h"
struct U { u8 p0[0x994]; s32 unk994; u8 p1[0x9EC - 0x998]; s32 unk9EC; u8 p2[4]; s32 unk9F4; u8 p3[0xAF4 - 0x9F8]; f32 unkAF4; u8 p4[0xBA4 - 0xAF8]; s32 unkBA4; };
struct T { u8 p0[0x5C]; f32 unk5C; s32 unk60; };
extern "C" U* func_00164070(T* s);
extern "C" void BossEggLancer_CStateWallLaser_vfunc04_LANCER(T* s) {
    U* u = func_00164070(s);
    s->unk60 = u->unk994;
    u->unk9F4 = 0;
    u->unkBA4 = u->unk9EC - 1;
    s->unk5C = u->unkAF4;
}
