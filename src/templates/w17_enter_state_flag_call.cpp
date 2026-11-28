// Family template: o = func_@A0@() (owner getter); self+0x5C = 0; self+0x60 = 0; self f32 +0x64 = 2.0f; func_0023B0D0(o, 0);
// func_@A1@(o); o word +@N0@ = 1; func_@A2@(o, 1, 0, 0). TENTATIVE roles. 108 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void* func_@A0@();
void func_0023B0D0(void* o, s32 a);
void func_@A1@(void* o);
void func_@A2@(void* o, s32 a, s32 b, s32 c);
}
extern "C" void func_@SELF@(u8* self) {
    u8* o = (u8*)func_@A0@();
    *(u32*)(self + 0x5C) = 0;
    *(u32*)(self + 0x60) = 0;
    *(f32*)(self + 0x64) = 2.0f;
    func_0023B0D0(o, 0);
    func_@A1@(o);
    *(u32*)(o + @N0@) = 1;
    func_@A2@(o, 1, 0, 0);
}
