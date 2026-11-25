// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 1; state->unk5C = 0; state->unk60 = 0;
// state->unk64 = 2.0f; func_@A1@(owner, 0); func_@A2@(owner); owner->unk@N1@ = 1; owner->unk@N2@ = 0;
// owner->unk@N3@ = func_@A3@()->unk1C; func_@A4@(owner, 1, 0, 0, 0.2f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Params1C {
    u8 unk0[0x1C];
    f32 unk1C;
};
extern "C" {
u8* func_@A0@(void* state);
void func_@A1@(void* owner, s32 a);
void func_@A2@(void* owner);
W9Params1C* func_@A3@();
void func_@A4@(void* owner, s32 a, s32 b, s32 c, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 1;
    *(u32*)(state + 0x5C) = 0;
    *(u32*)(state + 0x60) = 0;
    *(f32*)(state + 0x64) = 2.0f;
    func_@A1@(o, 0);
    func_@A2@(o);
    *(u32*)(o + @N1@) = 1;
    *(u32*)(o + @N2@) = 0;
    *(f32*)(o + @N3@) = func_@A3@()->unk1C;
    func_@A4@(o, 1, 0, 0, 0.2f);
}
