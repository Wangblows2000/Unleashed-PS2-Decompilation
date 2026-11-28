/*
 * func_000F1050 -- SLUS_218.46, 0x000F1050, 96 bytes. Names are placeholders.
 * Scans three 52-byte records at a0 for a word at +0x728 that is negative; on the first hit
 * returns func_000F0D30(a0, index, n, 0), otherwise returns 0.
 * TENTATIVE: parameter types; record stride; meaning of callee arguments.
 */
#include "common.h"
extern "C" s32 func_000F0D30(u8* a0, s32 index, s32 n, s32 flag);
extern "C" s32 func_000F1050(u8* a0, s32 n) {
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(a0 + i * 52 + 0x728) < 0) {
            return func_000F0D30(a0, i, n, 0);
        }
    }
    return 0;
}
