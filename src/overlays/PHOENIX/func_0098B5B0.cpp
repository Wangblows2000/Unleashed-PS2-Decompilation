#include "common.h"
struct O { u8 unk0[0xBB0]; s32 unkBB0; s32 unkBB4; s32 unkBB8; u8 pBC[4]; s32 unkBC0; s32 unkBC4; u8 pC8[4]; s32 unkBCC; };
extern "C" void func_0098E5D0(O*, s32, s32, s32, f32);
extern "C" void func_0098B5B0(O* s) {
    s->unkBB8 = 0; s->unkBC0 = 0; s->unkBC4 = 0; s->unkBCC = 0;
    func_0098E5D0(s, 0xB, 0, 0, 0.2f);
    s->unkBB4 = 0; s->unkBB0 = 0;
}
