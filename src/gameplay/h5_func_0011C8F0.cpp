/*
 * func_0011C8F0 -- SLUS_218.46, 0x0011C8F0, 92 bytes. Names are placeholders.
 * r = func_00157790(self, *(self+0x34) + 1); v = func_00118F40(self).
 * If v >= 0: func_001576B0(self, r) and returns 1; else returns -1.
 * TENTATIVE: parameter types and names; meaning of the calls.
 */
#include "common.h"
struct H5Obj11C8F0 {
    u8 pad0[0x34];
    s32 f34;
};
extern "C" void* func_00157790(void* self, s32 a);
extern "C" s32 func_00118F40(void* self);
extern "C" void func_001576B0(void* self, void* r);
extern "C" s32 func_0011C8F0(H5Obj11C8F0* self) {
    void* r = func_00157790(self, self->f34 + 1);
    s32 v = func_00118F40(self);
    if (v < 0) {
        return -1;
    }
    func_001576B0(self, r);
    return 1;
}
