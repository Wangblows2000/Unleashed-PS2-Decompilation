// Family template: o = func_@A0@() (owner getter); discarded vector temporary func_@A1@(o+@N0@, &D_@A2@) (vptr
// C_00866548); func_@A3@(o,@N1@); func_@A4@(o,@N2@); o word +@N3@ = 1. TENTATIVE roles. 100 bytes.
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
void func_@A3@(void* o, s32 a);
void func_@A4@(void* o, s32 a);
extern u8 D_@A2@[];
}
extern "C" void func_@SELF@() {
    u8* o = (u8*)func_@A0@();
    func_@A1@(o + @N0@, D_@A2@);
    func_@A3@(o, @N1@);
    func_@A4@(o, @N2@);
    *(u32*)(o + @N3@) = 1;
}
