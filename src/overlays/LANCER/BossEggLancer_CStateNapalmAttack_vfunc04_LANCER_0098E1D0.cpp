#include "common.h"
struct W { u8 unk0[0x80]; s32 unk80; };
struct X { u8 unk0[0xA8]; s32 unkA8; };
struct Q { u8 unk0[0x994]; W* unk994; u8 pad[0x9D8 - 0x998]; X* unk9D8; u8 pad2[0x9F0 - 0x9DC]; s32 unk9F0; s32 unk9F4; u8 pad3[0xAF4 - 0x9F8]; f32 unkAF4; };
struct O { u8 unk0[0x5C]; s32 unk5C; u8 pad[0x6C - 0x60]; f32 unk6C; u8 pad2[0x74 - 0x70]; W* unk74; };
extern "C" Q* func_00164070();
extern "C" void func_00447FE0(W*, s32, s32, f32);
extern "C" void BossEggLancer_CStateNapalmAttack_vfunc04_LANCER(O* s) {
    Q* q = func_00164070();
    s->unk74 = q->unk994;
    q->unk9F4 = 0;
    q->unk9F0 = 0;
    s->unk5C = q->unk9D8->unkA8;
    func_00447FE0(s->unk74, 1, 0, 30.0f);
    s->unk6C = q->unkAF4;
}
