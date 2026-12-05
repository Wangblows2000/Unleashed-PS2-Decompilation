/* ASM FALLBACK: no C attempt: inventory fragment inside 0x000E4BD0 (loop back-edge) running into 0x000E4C00, not a standalone function; out-of-range branches written as raw words */
#include "common.h"
#pragma schedule off
extern "C" asm void func_000E4BEC(void) {
    .word 0x5480FFFA
    .word 0x94820004
    addiu v0, zero, 0x1
    jr ra
    nop
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    lw v0, -0x5298(gp)
    .word 0x54400014
    .word 0x8F84AD68
}
#pragma schedule on
