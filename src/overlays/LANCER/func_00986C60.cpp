#include "common.h"
struct R { u8 unk0[0x70]; f32 unk70; f32 unk74; f32 unk78; };
struct O { u8 unk0[0x4D0]; u8 unk4D0[0xC4]; s32 unk594; u8 pad[0xD10 - 0x598]; u8 unkD10[0x100]; u8 unkE10[0x100]; s32 unkF10; u8 padF14[0xF20 - 0xF14]; u8 unkF20[0x44]; s32 unkF64; };
extern "C" void func_00986CF0(O*, void*);
extern "C" R* func_0039CD50(s32, s32);
extern "C" void func_0039CCB0(s32, s32, void*, void*);
extern "C" void func_001FA0D0(void*, f32, f32, f32);
extern "C" void func_0023B040(O*, s32, void*);
extern "C" void func_00986C60(O* s) {
    func_00986CF0(s, s->unkD10);
    func_00986CF0(s, s->unkE10);
    R* r = func_0039CD50(s->unk594, s->unkF10);
    func_0039CCB0(s->unk594, s->unkF10, s->unkF20, s->unk4D0);
    func_001FA0D0(s->unkF20, r->unk70, r->unk74, r->unk78);
    func_0023B040(s, s->unkF64, s->unkF20);
}
