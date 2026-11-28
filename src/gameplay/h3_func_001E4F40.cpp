/*
 * func_001E4F40 -- SLUS_218.46, 0x001E4F40, 40 bytes. Names are placeholders.
 * TENTATIVE: parameter types and names; meaning of fields and callees.
 */
#include "common.h"

extern "C" void func_001E4F40(u8* a0, s32 a1) {
    u32 i = 9;
    while (i != 0) {
        *(s32*)(a0 + 4 * i + 0x10F4) = *(s32*)(a0 + 4 * i + 0x10F0);
        i--;
    }
    *(s32*)(a0 + 0x10F4) = a1;
}
