/*
 * func_0010CF00 -- SLUS_218.46, 0x0010CF00, 48 bytes. Names are placeholders.
 * Returns D_007A93C0[idx] (u16) when idx < 0xDC, else 0xFFFF; idx = a0 truncated to u16.
 * TENTATIVE: parameter and return types; table name and size.
 */
#include "common.h"
extern u16 D_007A93C0[0xDC];
extern "C" u16 func_0010CF00(u32 a0) {
    u32 v = a0 & 0xFFFF;
    if (v >= 0xDC) {
        return 0xFFFF;
    }
    return D_007A93C0[v];
}
