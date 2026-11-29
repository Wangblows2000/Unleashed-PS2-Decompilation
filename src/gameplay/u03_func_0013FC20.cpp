/* ASM FALLBACK: branch-likely layout of the early loop exit not reproduced in C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0013FC20(void) {
    addiu v0, a0, 0x58
    subu v0, a1, v0
    bgez v0, L_0013FC38
    sra a3, v0, 3
    addiu v0, v0, 0x7
    sra a3, v0, 3
L_0013FC38:
    lw a2, 0x30(a0)
    lw a1, 0x2C(a0)
    lw v0, 0x0(a2)
    b L_0013FC6C
    addiu t0, zero, 0x1
L_0013FC4C:
    addu a0, a2, v1
    lw v1, 0x4(a0)
    slt v1, v1, a3
    bnel v1, zero, L_0013FC68
    lw v0, 0x0(a0)
    b L_0013FC78
    nop 
L_0013FC68:
    addiu t0, t0, 0x1
L_0013FC6C:
    slt v1, t0, a1
    bnel v1, zero, L_0013FC4C
    sll v1, t0, 3
L_0013FC78:
    jr ra
    nop 
}
