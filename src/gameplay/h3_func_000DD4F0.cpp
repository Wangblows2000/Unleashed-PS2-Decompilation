/*
 * func_000DD4F0 -- SLUS_218.46, 0x000DD4F0, 48 bytes. Names are placeholders.
 * Global pointer at D_00872D68; if nonnull, indexes a table at its +0x1C and returns (~entry != 0).
 * TENTATIVE: meaning of the global and table.
 */
#include "common.h"
extern void* D_00872D68;
extern "C" s32 func_000DD4F0(s32 idx) {
    if (D_00872D68 == 0) {
        return 0;
    }
    u32* tbl = *(u32**)((u8*)D_00872D68 + 0x1C);
    return (~tbl[idx]) != 0;
}
