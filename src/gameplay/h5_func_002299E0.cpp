/*
 * func_002299E0 -- SLUS_218.46, 0x002299E0, 64 bytes. Names are placeholders.
 * If *(self+0x4) == 0 returns 0. Else calls func_000DB420(tmp, a1, self+0x20) on a local 16-byte
 * buffer tmp, stores the address D_0084A2C0 at tmp+0xC, and returns 1.
 * TENTATIVE: parameter types and names; meaning of the calls and the stored address.
 */
#include "common.h"
extern u8 D_0084A2C0[];
struct H5Obj2299E0 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x18];
};
extern "C" void func_000DB420(void* p, s32 a1, void* a2);
extern "C" s32 func_002299E0(H5Obj2299E0* self, s32 a1) {
    u8 tmp[0x10];
    if (self->f4 == 0) {
        return 0;
    }
    func_000DB420(tmp, a1, (u8*)self + 0x20);
    *(void**)(tmp + 0xC) = D_0084A2C0;
    return 1;
}
