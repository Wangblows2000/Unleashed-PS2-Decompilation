/*
 * func_00119030 -- SLUS_218.46, 0x00119030, 80 bytes. Names are placeholders.
 * If a1 < 0: r = func_00157770(self). Else: r = func_00157790(self, a1 + *(self+0x34) - 1).
 * Then func_001576B0(self, r).
 * TENTATIVE: parameter types and names; meaning of the calls.
 */
#include "common.h"
struct H5Obj119030 {
    u8 pad0[0x34];
    s32 f34;
};
extern "C" s32 func_00157770(void* self);
extern "C" s32 func_00157790(void* self, s32 a);
extern "C" void func_001576B0(void* self, s32 a);
extern "C" void func_00119030(H5Obj119030* self, s32 a1) {
    s32 r;
    if (a1 >= 0) {
        r = func_00157790(self, a1 + self->f34 - 1);
    } else {
        r = func_00157770(self);
    }
    func_001576B0(self, r);
}
