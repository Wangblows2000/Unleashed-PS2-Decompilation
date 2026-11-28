/*
 * func_0010CF30 -- SLUS_218.46, 0x0010CF30, 68 bytes. Names are placeholders.
 * Linear search of D_007A93C0[0..0xDB] (u16) for the key a0 truncated to u16.
 * Returns the index (u16) on a hit, 0xFFFF on a miss.
 * TENTATIVE: parameter and return types; meaning of the table.
 */
#include "common.h"
extern u16 D_007A93C0[0xDC];
extern "C" u16 func_0010CF30(u32 a0) {
    u32 key = a0 & 0xFFFF;
    s32 i = 0;
    while (i < 0xDC) {
        if (D_007A93C0[i] == key) {
            return i & 0xFFFF;
        }
        i++;
    }
    return 0xFFFF;
}
