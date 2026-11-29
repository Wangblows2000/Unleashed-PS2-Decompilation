/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00535EA0(void);
extern "C" void func_00539180(void);
#pragma schedule off
extern "C" asm void func_005288A0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, zero, zero
    sq s6, 0x60(sp)
    daddu s7, a1, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, s7, zero
    lw v0, -0x4128(gp)
    addiu s0, zero, 0x1
    lw s4, 0x4(a0)
    lw s2, 0xC(a2)
    bne v0, s0, L00528900
    daddu v1, s0, zero
    addiu s2, s2, 0x4
    addiu v1, zero, 0x4
    addiu fp, zero, 0x20
L00528900:
    lw v0, 0x0(s3)
    beqz v0, L005289D8
    daddu s5, zero, zero
    sll v0, v1, 2
    sq v0, 0xA0(sp)
L00528914:
    lw v0, 0x0(s2)
    lw v1, 0x4C(s4)
    subu s6, v0, fp
    andi v0, v1, 0x600
    beqz v0, L00528938
    nop
    b L00528980
    daddu v1, zero, zero
    nop
L00528938:
    andi v0, v1, 0x100
    bnez v0, L00528950
    nop
    b L00528980
    addiu v1, zero, -0x1
    nop
L00528950:
    daddu a0, s4, zero
    daddu a1, s1, zero
    jal func_00535EA0
    daddu a2, zero, zero
    lw a2, 0x3C(s4)
    daddu a0, s6, zero
    daddu a1, s1, zero
    jal func_00539180
    daddu a3, zero, zero
    sw s1, 0x34(s4)
    addiu v1, zero, 0x1
    nop
L00528980:
    addiu v0, zero, 0x1
    beq v1, v0, L005289B0
    nop
    addiu v0, zero, -0x1
    beq v1, v0, L005289A8
    nop
    beqz v1, L005289C0
    nop
    b L005289C0
    nop
L005289A8:
    subu s0, v0, s5
    nop
L005289B0:
    lw v1, 0x38(s4)
    lq v0, 0xA0(sp)
    addu s1, s1, v1
    addu s2, s2, v0
L005289C0:
    lw v0, 0x0(s3)
    addiu s5, s5, 0x1
    sltu v0, s5, v0
    bnez v0, L00528914
    addiu s4, s4, 0x50
    nop
L005289D8:
    sw s7, 0x4(s3)
    daddu v0, s0, zero
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

