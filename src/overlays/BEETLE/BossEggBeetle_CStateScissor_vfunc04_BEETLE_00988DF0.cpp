#include "common.h"
struct W { u8 p0[0x7C]; s32 unk7C; };
struct U { u8 p0[0x994]; W* unk994; u8 p1[0xD64 - 0x998]; s32 unkD64; s32 unkD68; u8 p2[0xD7C - 0xD6C]; s32 unkD7C; u8 p3[4]; f32 unkD84; };
struct T { u8 p0[0x5C]; U* unk5C; W* unk60; s32 unk64; s32 unk68; };
extern "C" U* func_00164070(T* s);
extern "C" void func_00447C80(W* w);
extern "C" void func_00447FE0(W* w, s32 a, s32 b, f32 c);
extern "C" void BossEggBeetle_CStateScissor_vfunc04_BEETLE(T* s) {
    s->unk5C = func_00164070(s);
    s->unk60 = s->unk5C->unk994;
    s->unk64 = s->unk60->unk7C;
    s->unk68 = 0;
    s->unk5C->unkD64 = 0;
    s->unk5C->unkD68 = 0;
    s->unk5C->unkD7C = 0;
    s->unk5C->unkD84 = 1.0f;
    func_00447C80(s->unk60);
    func_00447FE0(s->unk60, 0, 0, 0.0f);
}
