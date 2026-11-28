#include "common.h"
struct O { u8 unk0[0xA08]; s32 unkA08; u8 pad[0xBBC - 0xA0C]; s32 unkBBC; };
extern f32 D_00870468;
extern "C" void func_0098E5D0(O*, s32, s32, s32, f32);
extern "C" void func_0098DC30(O* s) {
    if (s->unkA08 == 8) func_0098E5D0(s, 0x11, 0, 0, D_00870468);
    s->unkBBC = 1;
}
