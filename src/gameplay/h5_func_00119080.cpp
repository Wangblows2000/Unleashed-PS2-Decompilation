/*
 * func_00119080 -- SLUS_218.46, 0x00119080, 60 bytes. Names are placeholders.
 * If a1 >= 0: r = func_00157790(self, a1 + *(self+0x34) - 1). Else r = func_00157770(self).
 * Returns the word at r.
 * TENTATIVE: parameter types and names; return types of the calls.
 */
#include "common.h"
struct H5Obj119080 {
    u8 pad0[0x34];
    s32 f34;
};
extern "C" void* func_00157770(void* self);
extern "C" void* func_00157790(void* self, s32 a);
extern "C" s32 func_00119080(H5Obj119080* self, s32 a1) {
    void* r;
    if (a1 >= 0) {
        r = func_00157790(self, a1 + self->f34 - 1);
    } else {
        r = func_00157770(self);
    }
    return *(s32*)r;
}
