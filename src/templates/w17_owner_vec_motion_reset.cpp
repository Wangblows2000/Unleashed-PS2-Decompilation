// Family template: o = func_@A0@() (owner getter); self+@N1@ = 0; discarded vector temporary func_@A1@(self+0x60, o+@N0@)
// (vptr C_00866548); func_001F94D0(self+0x60, f32 o+@N2@); func_001F92E0(self+0x60, o+0x520); func_0023B0D0(o, 0);
// func_@A2@(o, @N3@, 0, 0, D_@A3@). TENTATIVE roles. 140 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_00866548 {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_00866548() {}
};
extern "C" {
void* func_@A0@();
C_00866548 func_@A1@(void* a, void* b);
void func_001F94D0(void* a, f32 f);
void func_001F92E0(void* a, void* b);
void func_0023B0D0(void* o, s32 a);
void func_@A2@(void* o, s32 a, s32 b, s32 c, f32 f);
extern f32 D_@A3@;
}
extern "C" void func_@SELF@(u8* self) {
    u8* o = (u8*)func_@A0@();
    *(u32*)(self + @N1@) = 0;
    func_@A1@(self + 0x60, o + @N0@);
    func_001F94D0(self + 0x60, *(f32*)(o + @N2@));
    func_001F92E0(self + 0x60, o + 0x520);
    func_0023B0D0(o, 0);
    func_@A2@(o, @N3@, 0, 0, D_@A3@);
}
