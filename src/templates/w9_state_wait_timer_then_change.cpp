// Family template: enemy state handler (TENTATIVE): owner = func_@A0@(state); p = func_@A1@() (twice, a parameter
// block); func_@A2@(owner, &state->unk60, (s32)p->unk14, p->unkC); if !func_@A3@(owner, &state->unk60, 0.5f) then
// func_@A4@(owner, &D_@A5@) (state change to a descriptor). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Params {
    u8 unk0[0xC];
    f32 unkC;
    u8 unk10[4];
    f32 unk14;
};
extern "C" {
extern u8 D_@A5@[];
void* func_@A0@(void* state);
W9Params* func_@A1@();
void func_@A2@(void* owner, void* timer, s32 n, f32 t);
s32 func_@A3@(void* owner, void* timer, f32 t);
void func_@A4@(void* owner, void* desc);
}
extern "C" void func_@SELF@(u8* state) {
    void* owner = func_@A0@(state);
    s32 n = (s32)func_@A1@()->unk14;
    func_@A2@(owner, state + 0x60, n, func_@A1@()->unkC);
    if (!func_@A3@(owner, state + 0x60, 0.5f)) {
        func_@A4@(owner, D_@A5@);
    }
}
