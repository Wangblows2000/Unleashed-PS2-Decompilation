/*
 * func_00238F60 -- SLUS_218.46, 0x00238F60, 88 bytes. Names are placeholders.
 * If *(self+0x50) != 0: func_001FA590(&loc.B, self+0x10, a1); func_000DB420(&loc.A, a1, &loc.B).
 * Then loc.A.d = loc.B.d = D_0084A2C0.
 * TENTATIVE: parameter types and names; meanings of the two local records.
 */
#include "common.h"
extern u8 D_0084A2C0[];
struct H5Obj238F60 {
    u8 pad0[0x10];
    u8 pad10[0x40];
    u8 f50;
};
struct H5Loc238F60 {
    u32 A[3];
    void* dA;
    u32 B[3];
    void* dB;
};
extern "C" void func_001FA590(void* a0, void* a1, void* a2);
extern "C" void func_000DB420(void* a0, void* a1, void* a2);
extern "C" void func_00238F60(H5Obj238F60* self, void* a1) {
    H5Loc238F60 loc;
    if (self->f50 != 0) {
        func_001FA590(loc.B, (u8*)self + 0x10, a1);
        func_000DB420(loc.A, a1, loc.B);
        loc.dA = D_0084A2C0;
        loc.dB = D_0084A2C0;
    }
}
