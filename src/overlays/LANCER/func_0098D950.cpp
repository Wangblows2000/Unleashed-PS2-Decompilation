#include "common.h"
struct W { u8 unk0[0x80]; s32 unk80; u8 pad[0x90 - 0x84]; f32 unk90; f32 unk94; };
struct Q { u8 unk0[0x994]; W* unk994; u8 pad[0x9D8 - 0x998]; W* unk9D8; u8 pad2[0x9F0 - 0x9DC]; s32 unk9F0; s32 unk9F4; };
struct O { u8 unk0[0x5C]; s32 unk5C; s32 unk60; f32 unk64; W* unk68; };
extern "C" Q* func_00164070();
extern "C" void func_00447FE0(W*, s32, s32, f32);
extern "C" void func_0098D950(O* s) {
    Q* q = func_00164070();
    s->unk68 = q->unk994;
    q->unk9F4 = 0;
    q->unk9F0 = 0;
    s->unk64 = q->unk9D8->unk90;
    s->unk5C = -1;
    s->unk60 = s->unk68->unk80;
    func_00447FE0(s->unk68, 0, 0, q->unk9D8->unk94);
}
