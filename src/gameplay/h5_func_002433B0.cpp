/*
 * func_002433B0 -- SLUS_218.46, 0x002433B0, 44 bytes. Names are placeholders.
 * If self+0xD0 is nonnull and the byte at self+0x20 is nonzero: returns 1; else returns 0.
 * TENTATIVE: parameter type and names.
 */
#include "common.h"
extern "C" s32 func_002433B0(u8* self) {
    if ((self + 0xD0) != 0) {
        if (self[0x20] != 0) {
            return 1;
        }
    }
    return 0;
}
