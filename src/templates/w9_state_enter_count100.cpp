// Family template (TENTATIVE): owner = func_@A0@(state); state->unk5C = @N0@; state words +0x60, +0x64, +0x68 = 0;
// func_@A1@(owner, @N1@, 0, 1, 0.2f); func_@A2@(owner, 0x136AE, 0). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* state);
extern "C" void func_@A1@(void* owner, s32 id, s32 b, s32 c, f32 t);
extern "C" void func_@A2@(void* owner, s32 id, s32 a);
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(state + 0x5C) = @N0@;
    *(u32*)(state + 0x60) = 0;
    *(u32*)(state + 0x64) = 0;
    *(u32*)(state + 0x68) = 0;
    func_@A1@(o, @N1@, 0, 1, 0.2f);
    func_@A2@(o, 0x136AE, 0);
}
