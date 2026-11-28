/*
 * func_0024C230 -- SLUS_218.46, 0x0024C230, 48 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_0024C230(u8* a0, s32 a1) {
    *(s32*)(a0 + 0x42C) = 0;
    *(s32*)(a0 + 0x428) = a1;
    if ((*(u16*)(a0 + 0x438) & 1) != 0) {
        *(s32*)(a0 + 0x42C) = a1;
    }
    *(s32*)(a0 + 0x1EFC) = 0;
    *(s32*)(a0 + 0x1E6C) = 0;
    *(s32*)(a0 + 0x1F00) = 0;
    *(s32*)(a0 + 0x1E70) = 0;
}
