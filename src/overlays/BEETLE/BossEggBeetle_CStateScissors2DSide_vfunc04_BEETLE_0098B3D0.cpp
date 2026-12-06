#include "common.h"
struct M { u8 u0[0x994]; s32 u994; u8 p[0xD64 - 0x998]; s32 uD64; s32 uD68; u8 p2[0xD78 - 0xD6C]; f32 uD78; s32 uD7C; f32 uD80; f32 uD84; u8 p3[0xDA8 - 0xD88]; s32 uDA8; };
struct O { u8 u0[0x5C]; M* u5C; s32 u60; s32 u64; s32 u68; };
extern "C" M* func_00164070();
extern "C" void BossEggBeetle_CStateScissors2DSide_vfunc04_BEETLE(O* s) {
    s->u5C = func_00164070();
    s->u60 = s->u5C->u994;
    s->u68 = 0;
    if (s->u5C->uDA8 < 2) { s->u64 = 1; } else { s->u64 = 2; }
    s->u5C->uD64 = 0;
    s->u5C->uD68 = 30;
    s->u5C->uD7C = 0;
    s->u5C->uD80 = 0.02f;
    s->u5C->uD78 = -18.0f;
    s->u5C->uD84 = 1.0f;
}
