// Family template (TENTATIVE): owner = func_@A0@(state); state words +0x5C, +0x60, +0x64 = 0; state->unk68 = 4.0f;
// func_@A1@(owner, 0); func_@A2@(owner, @N0@, 0, 0, 0.2f); owner->unk@N1@ = 1. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* state);
extern "C" void func_@A1@(void* owner, s32 a);
extern "C" void func_@A2@(void* owner, s32 id, s32 b, s32 c, f32 t);
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(state + 0x5C) = 0;
    *(u32*)(state + 0x60) = 0;
    *(u32*)(state + 0x64) = 0;
    *(f32*)(state + 0x68) = 4.0f;
    func_@A1@(o, 0);
    func_@A2@(o, @N0@, 0, 0, 0.2f);
    *(u32*)(o + @N1@) = 1;
}
