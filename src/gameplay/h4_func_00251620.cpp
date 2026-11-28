/*
 * func_00251620 -- SLUS_218.46, 0x00251620, 88 bytes. Names are placeholders.
 * Searches 16 records of 32 bytes at a0 for the word at +0x2BE0 equal to a1; on a match copies
 * the three floats at +0x2BD0..+0x2BD8 into a2 and the word at +0x2BE8 into a3, returns 1.
 * Returns 0 when no record matches.
 * TENTATIVE: record layout; meaning of fields.
 */
#include "common.h"
extern "C" s32 func_00251620(u8* a0, s32 a1, f32* a2, s32* a3) {
    for (s32 i = 0; i < 16; i++) {
        u8* e = a0 + i * 32;
        if (*(s32*)(e + 0x2BE0) == a1) {
            f32 c2 = *(f32*)(e + 0x2BD8);
            f32 c1 = *(f32*)(e + 0x2BD4);
            f32 c0 = *(f32*)(e + 0x2BD0);
            a2[0] = c0;
            a2[1] = c1;
            a2[2] = c2;
            *a3 = *(s32*)(e + 0x2BE8);
            return 1;
        }
    }
    return 0;
}
