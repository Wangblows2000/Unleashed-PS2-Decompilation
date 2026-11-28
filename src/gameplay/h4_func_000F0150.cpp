/*
 * func_000F0150 -- SLUS_218.46, 0x000F0150, 72 bytes. Names are placeholders.
 * Scans three 52-byte records starting at a0; returns record base + 0x6FC when the word at
 * record + 0x728 equals the second argument, else 0.
 * TENTATIVE: parameter types; record stride and field meanings.
 */
#include "common.h"
extern "C" void* func_000F0150(u8* a0, s32 a1) {
    for (s32 i = 0; i < 3; i++) {
        u8* rec = a0 + i * 52;
        if (*(s32*)(rec + 0x728) == a1) {
            return rec + 0x6FC;
        }
    }
    return 0;
}
