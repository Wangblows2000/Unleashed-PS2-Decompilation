#include "common.h"
struct O { u8 unk0[0x520]; u8 unk520[0xC1C - 0x520]; s32 unkC1C; };

extern "C" void func_0098E5D0(O*, s32, f32, s32, s32);
extern "C" void func_00987D60(O*, s32, void*, s32);
extern "C" void func_00997FB0(O* s) {
    func_0098E5D0(s, 0x19, 0.2f, 1, 0);
    func_00987D60(s, 0x15, s->unk520, 0);
    s->unkC1C = 1;
}
