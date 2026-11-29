/* ASM FALLBACK: non-MW code generation ($at, movz, nop after jal; GCC-style); MW C cannot reproduce */
#include "common.h"
extern "C" void func_005483E0();
#pragma schedule off
extern "C" asm void func_0053C430(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x8(a0)
    daddu s0, a0, zero
    sw zero, 0x4(v1)
    sw zero, 0xC(a0)
    lw a0, 0x8(a0)
    lw v1, 0x8(a0)
    lw a1, 0x4(a0)
    dsll32 v1, v1, 2
    addiu a2, a1, 0x1
    dsrl32 v1, v1, 2
    slt at, v1, a2
    beqz at, L53C488
    nop
    sll a1, v1, 1
    slt at, a2, a1
    movz a1, a2, at
    jal func_005483E0
    addiu a2, zero, 0x1
    nop
L53C488:
    lw v1, 0x8(s0)
    lw a0, 0x4(v1)
    lw v1, 0x0(v1)
    addu v1, v1, a0
    sb zero, 0x0(v1)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
