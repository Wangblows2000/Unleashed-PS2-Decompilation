/* ASM FALLBACK: non-tail conditional call; MW copies a0 to a2 and uses beqz layout */
#include "common.h"
extern "C" void func_0025B3C0(void);
#pragma schedule off
extern "C" asm void func_0025C0F0(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    lw v1, 0x8(a1)
    andi v1, v1, 0x20
    beql v1, zero, L0025C118
    ld ra, 0x0(sp)
    lw a1, 0x10(a0)
    jal func_0025B3C0
    lw a0, 0xC(a0)
    ld ra, 0x0(sp)
L0025C118:
    jr ra
    addiu sp, sp, 0x10
}
