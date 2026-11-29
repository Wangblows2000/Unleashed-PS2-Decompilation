/* ASM FALLBACK: beqz+nop vs beql on the first flag test (compiler emits beql) */
#include "common.h"
#pragma schedule off
extern "C" void func_00536420(void);
extern "C" asm void func_00523C60(void) {
    addiu sp, sp, -0x10
    lui v1, 0x8A
    sd ra, 0x0(sp)
    lw v1, -0x3710(v1)
    beqz v1, L1
    nop 
    lui v1, 0x8A
    lw v1, -0x36A8(v1)
    beql v1, zero, L2
    ld ra, 0x0(sp)
    jal func_00536420
    daddu a0, zero, zero
    lui v1, 0x8A
    b L3
    sw zero, -0x36A8(v1)
L1:
    lui v1, 0x8A
    addiu a0, zero, 0x1
    lw v1, -0x36A8(v1)
    beq v1, a0, L3
    nop 
    jal func_00536420
    nop 
    addiu a0, zero, 0x1
    lui v1, 0x8A
    sw a0, -0x36A8(v1)
L3:
    ld ra, 0x0(sp)
L2:
    jr ra
    addiu sp, sp, 0x10
}
