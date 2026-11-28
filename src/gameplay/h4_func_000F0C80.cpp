/*
 * func_000F0C80 -- SLUS_218.46, 0x000F0C80, 88 bytes. Names are placeholders.
 * Scans three 48-byte records at a0 for a word at +0x1A8 equal to 9; on the first hit calls
 * func_000F0960(a0, index, n) and returns.
 * TENTATIVE: parameter types; record stride; meaning of value 9 and callee arguments.
 */
#include "common.h"
extern "C" void func_000F0960(u8* a0, s32 index, s32 n);
extern "C" void func_000F0C80(u8* a0, s32 n) {
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(a0 + i * 48 + 0x1A8) == 9) {
            func_000F0960(a0, i, n);
            return;
        }
    }
}
