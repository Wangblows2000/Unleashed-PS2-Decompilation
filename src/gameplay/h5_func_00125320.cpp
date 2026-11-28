/*
 * func_00125320 -- SLUS_218.46, 0x00125320, 80 bytes. Names are placeholders.
 * Returns 1 when any of these holds, else 0: self->0x18 == 0xA; self->0x0 == 0; self->0x0 == 0x7D;
 * self->0x0 == 0x3B.
 * TENTATIVE: parameter type and names; meaning of the constants.
 */
#include "common.h"
struct H5Obj125320 {
    s32 f0;
    u8 pad4[0x14];
    s32 f18;
};
extern "C" u8 func_00125320(H5Obj125320* self) {
    return (self->f18 == 0xA) || (self->f0 == 0) || (self->f0 == 0x7D) || (self->f0 == 0x3B);
}
