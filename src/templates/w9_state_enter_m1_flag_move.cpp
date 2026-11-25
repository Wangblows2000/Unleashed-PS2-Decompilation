// Family template (TENTATIVE): owner = func_@A0@(state); state->unk5C = 0; state->unk60 = -1; state->unk64 = 0;
// owner->unk@N0@ = 1; func_@A1@(owner, 0, 0, 0, 1.0f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* state);
extern "C" void func_@A1@(void* owner, s32 a, s32 b, s32 c, f32 t);
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(state + 0x5C) = 0;
    *(s32*)(state + 0x60) = -1;
    *(u32*)(state + 0x64) = 0;
    *(u32*)(o + @N0@) = 1;
    func_@A1@(o, 0, 0, 0, 1.0f);
}
