/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0013EAD0(void);
extern "C" void __dla__FPv_thunk(void);
extern "C" void func_0014B7D0(void);
#pragma schedule off
extern "C" asm void func_0014B130(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s1, 0x24(a0)
    slti at, s1, 0x4
    beqz at, L0014B15C
    daddu s3, a0, zero
    addiu s1, zero, 0x4
L0014B15C:
    lw s0, 0x20(s3)
    lw a2, 0x28(s3)
    bgez s1, L0014B174
    sra a0, s1, 2
    addiu v1, s1, 0x3
    sra a0, v1, 2
L0014B174:
    subu v1, s1, a0
    slt v1, a2, v1
    bnel v1, zero, L0014B214
    slt at, a0, a2
    sll s2, s1, 1
    sll v0, s1, 3
    addu v0, v0, s2
    jal func_0013EAD0
    sll a0, v0, 2
    lui v1, 0x100
    daddu a1, zero, zero
    b L0014B1DC
    ori a0, v1, 0x1
    sll v1, a1, 2
L0014B1AC:
    addu v1, v1, a1
    sll v1, v1, 2
    addu v1, v0, v1
    beql v1, zero, L0014B1D8
    sw zero, 0x10(v1)
    sw a0, 0x0(v1)
    sw zero, 0x4(v1)
    sw a0, 0x8(v1)
    sw zero, 0xC(v1)
    sw zero, 0x10(v1)
    sw zero, 0x10(v1)
L0014B1D8:
    addiu a1, a1, 0x1
L0014B1DC:
    slt v1, a1, s2
    bnel v1, zero, L0014B1AC
    sll v1, a1, 2
    sw s2, 0x24(s3)
    sw v0, 0x20(s3)
    lw v1, 0x24(s3)
    addiu a0, v1, -0x1
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    b L0014B34C
    sw v0, 0x1C(s3)
    slt at, a0, a2
L0014B214:
    bnez at, L0014B2C0
    nop
    slti at, s1, 0x5
    bnez at, L0014B2C0
    nop
    bgez s1, L0014B238
    sra s2, s1, 1
    addiu v0, s1, 0x1
    sra s2, v0, 1
L0014B238:
    sll v0, s2, 2
    addu v0, v0, s2
    jal func_0013EAD0
    sll a0, v0, 2
    lui v1, 0x100
    daddu a1, zero, zero
    b L0014B28C
    ori a0, v1, 0x1
    sll v1, a1, 2
L0014B25C:
    addu v1, v1, a1
    sll v1, v1, 2
    addu v1, v0, v1
    beql v1, zero, L0014B288
    sw zero, 0x10(v1)
    sw a0, 0x0(v1)
    sw zero, 0x4(v1)
    sw a0, 0x8(v1)
    sw zero, 0xC(v1)
    sw zero, 0x10(v1)
    sw zero, 0x10(v1)
L0014B288:
    addiu a1, a1, 0x1
L0014B28C:
    slt v1, a1, s2
    bnel v1, zero, L0014B25C
    sll v1, a1, 2
    sw s2, 0x24(s3)
    sw v0, 0x20(s3)
    lw v1, 0x24(s3)
    addiu a0, v1, -0x1
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    b L0014B34C
    sw v0, 0x1C(s3)
L0014B2C0:
    beql a1, zero, L0014B474
    ld ra, 0x40(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    jal func_0013EAD0
    sll a0, v0, 2
    lui v1, 0x100
    daddu a1, zero, zero
    b L0014B31C
    ori a0, v1, 0x1
    sll v1, a1, 2
L0014B2EC:
    addu v1, v1, a1
    sll v1, v1, 2
    addu v1, v0, v1
    beql v1, zero, L0014B318
    sw zero, 0x10(v1)
    sw a0, 0x0(v1)
    sw zero, 0x4(v1)
    sw a0, 0x8(v1)
    sw zero, 0xC(v1)
    sw zero, 0x10(v1)
    sw zero, 0x10(v1)
L0014B318:
    addiu a1, a1, 0x1
L0014B31C:
    slt v1, a1, s1
    bnel v1, zero, L0014B2EC
    sll v1, a1, 2
    sw s1, 0x24(s3)
    sw v0, 0x20(s3)
    lw v1, 0x24(s3)
    addiu a0, v1, -0x1
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    sw v0, 0x1C(s3)
L0014B34C:
    sw zero, 0x28(s3)
    b L0014B38C
    daddu s2, zero, zero
    sll v1, s2, 2
L0014B35C:
    lui v0, 0x100
    addu v1, v1, s2
    ori v0, v0, 0x1
    sll v1, v1, 2
    addu a2, s0, v1
    lw v1, 0x8(a2)
    beql v1, v0, L0014B38C
    addiu s2, s2, 0x1
    daddu a0, s3, zero
    jal func_0014B7D0
    addiu a1, a2, 0x8
    addiu s2, s2, 0x1
L0014B38C:
    slt v0, s2, s1
    bnel v0, zero, L0014B35C
    sll v1, s2, 2
    b L0014B450
    daddu s3, zero, zero
    sll v0, s3, 2
L0014B3A4:
    addu v0, v0, s3
    sll v0, v0, 2
    addu s2, s0, v0
    beql s2, zero, L0014B450
    addiu s3, s3, 0x1
    addiu v0, s2, 0x8
    beqz v0, L0014B404
    nop
    lw v1, 0x8(s2)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014B404
    nop
    lw v1, 0xC(s2)
    addiu a0, s2, 0xC
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014B404
    sw v0, 0x4(v1)
    lw a0, 0x0(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014B404:
    beqz s2, L0014B44C
    nop
    lw v1, 0x0(s2)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014B44C
    nop
    lw v1, 0x4(s2)
    addiu a0, s2, 0x4
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014B44C
    sw v0, 0x4(v1)
    lw a0, 0x0(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014B44C:
    addiu s3, s3, 0x1
L0014B450:
    slt v0, s3, s1
    bnel v0, zero, L0014B3A4
    sll v0, s3, 2
    sll v0, s1, 2
    daddu a0, s0, zero
    addu v0, v0, s1
    jal __dla__FPv_thunk
    sll a1, v0, 2
    ld ra, 0x40(sp)
L0014B474:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

