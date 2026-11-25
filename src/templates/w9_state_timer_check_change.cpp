// Family template (TENTATIVE): enemy state update: owner = func_@A0@(state); if func_@A1@(owner): state->unk5C +=
// (1/60) * *func_@A2@(state); if state->unk5C > state->unk60 then func_@A3@(owner, &D_@A4@). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9TimerState {
    u8 unk0[0x5C];
    f32 unk5C;
    f32 unk60;
};
extern "C" {
extern u8 D_@A4@[];
void* func_@A0@(void* state);
s32 func_@A1@(void* owner);
f32* func_@A2@(void* state);
void func_@A3@(void* owner, void* desc);
}
extern "C" void func_@SELF@(W9TimerState* state) {
    void* owner = func_@A0@(state);
    if (func_@A1@(owner)) {
        state->unk5C = state->unk5C + 0.016666668f * *func_@A2@(state);
        if (state->unk5C > state->unk60) {
            func_@A3@(owner, D_@A4@);
        }
    }
}
