// Family template (TENTATIVE): enemy state enter: owner = func_@A0@(state); owner->unkDAC = 0; state->unk5C = 0;
// state->unk60 = 0; state->unk64 = 1.0f; if owner->unkD78 then owner->unkD8C = 0; if !owner->unkD8C then
// func_@A1@(owner, @N0@, 0, 0, 0, 0.2f); func_@A2@(owner, 2); if !owner->unkDA4 then owner->unkD74 = 1;
// owner->unkD9C = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9State {
    u8 unk0[0x5C];
    u32 unk5C;
    u32 unk60;
    f32 unk64;
};
struct W9Owner {
    u8 unk0[0xD74];
    u32 unkD74;
    u32 unkD78;
    u8 unkD7C[0x10];
    u32 unkD8C;
    u8 unkD90[0xC];
    u32 unkD9C;
    u8 unkDA0[4];
    u32 unkDA4;
    u8 unkDA8[4];
    u32 unkDAC;
};
extern "C" {
W9Owner* func_@A0@(void* state);
void func_@A1@(void* owner, s32 id, s32 a, s32 b, s32 c, f32 t);
void func_@A2@(void* owner, s32 a);
}
extern "C" void func_@SELF@(W9State* state) {
    W9Owner* o = func_@A0@(state);
    o->unkDAC = 0;
    state->unk5C = 0;
    state->unk60 = 0;
    state->unk64 = 1.0f;
    if (o->unkD78) {
        o->unkD8C = 0;
    }
    if (!o->unkD8C) {
        func_@A1@(o, @N0@, 0, 0, 0, 0.2f);
    }
    func_@A2@(o, 2);
    if (!o->unkDA4) {
        o->unkD74 = 1;
    }
    o->unkD9C = 0;
}
