/*
 * func_00227A80 -- SLUS_218.46, 0x00227A80, 64 bytes. Names are placeholders.
 * Calls func_0067EB10(a0, *(self+0x4), *(self+0xC) * 44) and returns 1.
 * TENTATIVE: parameter types and names; meaning of the call and the 44-byte element.
 */
#include "common.h"
struct H5Obj227A80 {
    u8 pad0[4];
    void* f4;
    s32 f8;
    s32 fC;
};
extern "C" void func_0067EB10(void* a0, void* a1, s32 a2);
extern "C" s32 func_00227A80(H5Obj227A80* self, void* a1) {
    func_0067EB10(a1, self->f4, self->fC * 44);
    return 1;
}
