// Family template: o = func_@A0@() (owner getter); discarded vector temporary func_@A1@(o+@N0@, &D_@A2@) (vptr
// C_00866548); func_@A3@(o,@N1@,0,0,0,D_@A4@); o word +@N2@ = 0. TENTATIVE roles. 100 bytes.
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
void func_@A3@(void* o, s32 a, s32 b, s32 c, s32 d, f32 f);
extern u8 D_@A2@[];
extern f32 D_@A4@;
}
extern "C" void func_@SELF@() {
    u8* o = (u8*)func_@A0@();
    func_@A1@(o + @N0@, D_@A2@);
    func_@A3@(o, @N1@, 0, 0, 0, D_@A4@);
    *(u32*)(o + @N2@) = 0;
}
