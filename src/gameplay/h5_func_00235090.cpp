/*
 * func_00235090 -- SLUS_218.46, 0x00235090, 48 bytes. Names are placeholders.
 * e = *(self+0x24) + a1 * 12. If (e->0 & 1) != 0 returns e->8; else returns (u32)e + 1.
 * TENTATIVE: parameter and field types and names; entry size 12.
 */
#include "common.h"
struct H5Tab235090 {
    u8 pad0[0x24];
    u8* f24;
};
extern "C" s32 func_00235090(H5Tab235090* self, s32 a1) {
    u32* e = (u32*)(self->f24 + a1 * 12);
    if ((e[0] & 1) != 0) {
        return e[2];
    }
    return (s32)e + 1;
}
