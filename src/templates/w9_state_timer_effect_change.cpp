// Family template (TENTATIVE): owner = func_@A0@(state); state->unk5C += (1/60) * *func_@A1@(state); if
// state->unk5C > state->unk60: { if owner->unk@N0@ then func_@A2@(owner->unk@N0@, owner); func_@A3@(owner, &D_@A4@) }.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9TimerState {
    u8 unk0[0x5C];
    f32 unk5C;
    f32 unk60;
};
extern "C" {
extern u8 D_@A4@[];
u8* func_@A0@(void* state);
f32* func_@A1@(void* state);
void func_@A2@(void* p, void* owner);
void func_@A3@(void* owner, void* desc);
}
extern "C" void func_@SELF@(W9TimerState* state) {
    u8* owner = func_@A0@(state);
    state->unk5C = state->unk5C + 0.016666668f * *func_@A1@(state);
    if (state->unk5C > state->unk60) {
        if (*(void**)(owner + @N0@)) {
            func_@A2@(*(void**)(owner + @N0@), owner);
        }
        func_@A3@(owner, D_@A4@);
    }
}
