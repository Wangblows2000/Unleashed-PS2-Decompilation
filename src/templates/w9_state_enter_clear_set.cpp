// Family template: enemy state enter handler (TENTATIVE): owner = func_@A0@(state); state->unk@N1@ = 0;
// func_@A1@(owner, @N0@, 1, 0, 0, 0.2f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void* func_@A0@(void* state);
void func_@A1@(void* owner, s32 id, s32 a, s32 b, s32 c, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    void* owner = func_@A0@(state);
    *(u32*)(state + @N1@) = 0;
    func_@A1@(owner, @N0@, 1, 0, 0, 0.2f);
}
