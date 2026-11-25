// Family template (TENTATIVE): enemy state enter: owner = func_@A0@(state); state->unk5C = 0; state->unk60 = 0;
// func_@A1@(owner, @N0@, 1, 0, 0.2f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void* func_@A0@(void* state);
void func_@A1@(void* owner, s32 id, s32 a, s32 b, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    void* owner = func_@A0@(state);
    *(u32*)(state + 0x5C) = 0;
    *(u32*)(state + 0x60) = 0;
    func_@A1@(owner, @N0@, 1, 0, 0.2f);
}
