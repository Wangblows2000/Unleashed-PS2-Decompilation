/* ASM FALLBACK: C attempt did not reproduce the original scheduling (no branch-likely) */
#include "common.h"
extern "C" void func_005182E0(void);
extern "C" void Matrix4_Multiply(void);
#pragma schedule off
extern "C" asm void func_005293C0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, a3, zero
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x28(a1)
    blez v1, L005294C0
    daddu s3, zero, zero
    daddu s1, a2, zero
    daddu s2, zero, zero
L00529404:
    lw a0, 0x30(s4)
    addiu v1, zero, -0x1
    addu s0, a0, s2
    lh a0, 0x4(s0)
    beq a0, v1, L005294A8
    nop
    beqz s6, L00529468
    nop
    sll v0, a0, 6
    daddu a1, s6, zero
    addu a0, s5, v0
    jal Matrix4_Multiply
    daddu a2, s1, zero
    lw v1, 0x0(s0)
    andi v1, v1, 0x8
    bnez v1, L005294A8
    nop
    lh v0, 0x4(s0)
    addiu a2, s0, 0x30
    sll v0, v0, 6
    addu a0, s5, v0
    jal Matrix4_Multiply
    daddu a1, a0, zero
    b L005294A8
    nop
L00529468:
    lw v0, 0x0(s0)
    andi v0, v0, 0x8
    bnez v0, L00529498
    nop
    sll v0, a0, 6
    addiu a2, s0, 0x30
    addu a0, s5, v0
    jal Matrix4_Multiply
    daddu a1, s1, zero
    b L005294A8
    nop
    nop
L00529498:
    sll v0, a0, 6
    addu a0, s5, v0
    jal func_005182E0
    daddu a1, s1, zero
L005294A8:
    lw v1, 0x28(s4)
    addiu s3, s3, 0x1
    addiu s2, s2, 0x90
    slt v1, s3, v1
    bnez v1, L00529404
    addiu s1, s1, 0x40
L005294C0:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

