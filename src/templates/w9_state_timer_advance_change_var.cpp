// Family template (TENTATIVE): as w9_state_timer_advance_change, but the state change takes the value of the global
// word D_@A3@ (not its address): if state->unk60 > state->unk64 then func_@A2@(owner, D_@A3@). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9TimerState {
    u8 unk0[0x60];
    f32 unk60;
    f32 unk64;
};
extern "C" {
extern u32 D_@A3@[4];
void* func_@A0@(void* state);
f32* func_@A1@(void* state);
void func_@A2@(void* owner, u32 desc);
}
extern "C" void func_@SELF@(W9TimerState* state) {
    void* owner = func_@A0@(state);
    state->unk60 = state->unk60 + 0.016666668f * *func_@A1@(state);
    if (state->unk60 > state->unk64) {
        func_@A2@(owner, D_@A3@[0]);
    }
}
