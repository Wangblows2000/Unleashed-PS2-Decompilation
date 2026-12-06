/*
 * func_00238F00 -- SLUS_218.46, 0x00238F00, 96 bytes. Names are placeholders.
 * If *(self+0x50) != 0: func_001FA620(&loc.B, self+0x10, a1); func_000DB420(&loc.A, a1, &loc.B);
 * loc.A.d = loc.B.d = D_0084A2C0; Vec3_Normalize(a1).
 * TENTATIVE: parameter types and names; meanings of the two local records and calls.
 */
#include "common.h"
extern u8 D_0084A2C0[];
struct H5Obj238F00 {
    u8 pad0[0x10];
    u8 pad10[0x40];
    u8 f50;
};
struct H5Loc238F00 {
    u32 A[3];
    void* dA;
    u32 B[3];
    void* dB;
};
extern "C" void func_001FA620(void* a0, void* a1, void* a2);
extern "C" void func_000DB420(void* a0, void* a1, void* a2);
extern "C" void Vec3_Normalize(void* a0);
extern "C" void func_00238F00(H5Obj238F00* self, void* a1) {
    H5Loc238F00 loc;
    if (self->f50 != 0) {
        func_001FA620(loc.B, (u8*)self + 0x10, a1);
        func_000DB420(loc.A, a1, loc.B);
        loc.dA = D_0084A2C0;
        loc.dB = D_0084A2C0;
        Vec3_Normalize(a1);
    }
}
