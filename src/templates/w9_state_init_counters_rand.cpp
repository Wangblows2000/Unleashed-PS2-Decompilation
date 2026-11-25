// Family template (TENTATIVE): as w9_state_init_counters, then state->unk6C = 0.5f + 0.5f * (rand-like func_@A1@()
// / 2^31) and state->unk70 = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* state);
extern "C" s32 func_@A1@();
extern "C" void func_@SELF@(u8* state) {
    func_@A0@(state);
    *(u32*)(state + 0x5C) = 1;
    *(u32*)(state + 0x60) = 0;
    *(u32*)(state + 0x64) = 0;
    *(u32*)(state + 0x68) = 0;
    *(f32*)(state + 0x6C) = 0.5f + 0.5f * (4.656612873077393e-10f * (f32)func_@A1@());
    *(u32*)(state + 0x70) = 0;
}
