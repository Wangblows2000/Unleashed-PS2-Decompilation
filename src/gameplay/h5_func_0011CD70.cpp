/*
 * func_0011CD70 -- SLUS_218.46, 0x0011CD70, 96 bytes. Names are placeholders.
 * func_001190C0(self, 2); func_001192E0(self, -1, &tmp); if self->f80->f9C != 0 calls it as
 * (self, 0x007AAE38, tmp). Returns 0.
 * TENTATIVE: parameter types and names; meaning of the callback and the constant.
 */
#include "common.h"
extern u8 D_007AAE38[];
typedef void (*H5Fn11CD70)(void* self, void* a1, s32 a2);
struct H5Sub11CD70 {
    u8 pad0[0x9C];
    H5Fn11CD70 f9C;
};
struct H5Obj11CD70 {
    u8 pad0[0x80];
    H5Sub11CD70* f80;
};
extern "C" void func_001190C0(void* self, s32 a);
extern "C" void func_001192E0(void* self, s32 a, s32* out);
extern "C" s32 func_0011CD70(H5Obj11CD70* self) {
    s32 tmp;
    func_001190C0(self, 2);
    func_001192E0(self, -1, &tmp);
    if (self->f80->f9C != 0) {
        self->f80->f9C(self, (void*)D_007AAE38, tmp);
    }
    return 0;
}
