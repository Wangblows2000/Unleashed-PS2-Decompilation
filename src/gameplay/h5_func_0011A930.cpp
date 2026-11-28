/*
 * func_0011A930 -- SLUS_218.46, 0x0011A930, 88 bytes. Names are placeholders.
 * r = a1 >= 0 ? func_00157790(self, a1 + *(self+0x34) - 1) : func_00157770(self).
 * Copies the word and the float at r+0 and r+4 to d+0 and d+4. Returns 0.
 * TENTATIVE: parameter and record types and names.
 */
#include "common.h"
struct H5Obj11A930 {
    u8 pad0[0x34];
    s32 f34;
};
struct H5Rec11A930 {
    s32 w;
    f32 f;
};
extern "C" void* func_00157770(void* self);
extern "C" void* func_00157790(void* self, s32 a);
extern "C" s32 func_0011A930(H5Obj11A930* self, s32 a1, H5Rec11A930* d) {
    H5Rec11A930* r;
    if (a1 >= 0) {
        r = (H5Rec11A930*)func_00157790(self, a1 + self->f34 - 1);
    } else {
        r = (H5Rec11A930*)func_00157770(self);
    }
    d->w = r->w;
    d->f = r->f;
    return 0;
}
