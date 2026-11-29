/* ASM FALLBACK: C attempts did not reproduce the original (inline buffer push and variant dtor layout) */
#include "common.h"
extern "C" void func_0013EAE0(void);
extern "C" void func_0013EB80(void);
extern "C" void func_0014B650(void);
extern "C" void func_0067DA40(void);
#pragma schedule off
extern "C" asm void func_0013E820(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    sw zero, 0x38(a0)
L0013E83C:
    lw v0, 0x38(s1)
L0013E840:
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnez at, L0013E87C
    lb s0, 0x2C(s1)
    sll s2, v0, 1
    beql s2, zero, L0013E868
    addiu s2, zero, 0x4
    b L0013E86C
    lw a0, 0x34(s1)
    addiu s2, zero, 0x4
L0013E868:
    lw a0, 0x34(s1)
L0013E86C:
    jal func_0013EAE0
    daddu a2, s2, zero
    sw v0, 0x34(s1)
    sw s2, 0x3C(s1)
L0013E87C:
    lw v1, 0x38(s1)
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v0, v0, v1
    beql v0, zero, L0013E8A0
    lw a0, 0x28(s1)
    sb s0, 0x0(v0)
    lw a0, 0x28(s1)
L0013E8A0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013E8D0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E8D0:
    beql s0, zero, L0013E8E4
    sb zero, 0x2C(s1)
    b L0013E8E4
    sb s0, 0x2C(s1)
    sb zero, 0x2C(s1)
L0013E8E4:
    lw v0, 0x14(s1)
    addiu v0, v0, 0x1
    sw v0, 0x14(s1)
    jal func_0067DA40
    lbu a0, 0x2C(s1)
    bnel v0, zero, L0013E840
    lw v0, 0x38(s1)
    lbu v1, 0x2C(s1)
    addiu v0, zero, 0x5F
    beq v1, v0, L0013E83C
    nop
    lw v0, 0x38(s1)
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnel at, zero, L0013E954
    lw v1, 0x38(s1)
    sll s0, v0, 1
    beql s0, zero, L0013E93C
    addiu s0, zero, 0x4
    b L0013E940
    lw a0, 0x34(s1)
    addiu s0, zero, 0x4
L0013E93C:
    lw a0, 0x34(s1)
L0013E940:
    jal func_0013EAE0
    daddu a2, s0, zero
    sw v0, 0x34(s1)
    sw s0, 0x3C(s1)
    lw v1, 0x38(s1)
L0013E954:
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v1, v0, v1
    beql v1, zero, L0013E978
    lw a1, 0x34(s1)
    lb v0, -0x74AC(gp)
    sb v0, 0x0(v1)
    lw a1, 0x34(s1)
L0013E978:
    lui v0, 0x100
    ori v0, v0, 0x1
    sw v0, 0x48(sp)
    sw zero, 0x4C(sp)
    lw a0, 0x30(s1)
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x44(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013E9B8
    sw a0, 0x40(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013E9B8:
    lw a0, 0x4(s1)
    addiu a1, sp, 0x40
    jal func_0014B650
    addiu a2, sp, 0x48
    lw v1, 0x40(sp)
    andi s0, v0, 0xFF
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013EA08
    nop
    lw v1, 0x44(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013EA08
    sw v0, 0x4(v1)
    lw a0, 0x44(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013EA08:
    beql s0, zero, L0013EA54
    lw v1, 0x48(sp)
    lw v1, 0x48(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013EA90
    lw s0, 0x4C(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, -0x1
    bnez v0, L0013EA90
    sw v0, 0x4(s0)
    lw a0, 0x4C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0013EA94
    addiu v0, zero, 0x102
    lw v1, 0x48(sp)
L0013EA54:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013EA90
    addiu s0, zero, 0x102
    lw v1, 0x4C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013EA8C
    sw v0, 0x4(v1)
    lw a0, 0x4C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013EA8C:
    addiu s0, zero, 0x102
L0013EA90:
    addiu v0, zero, 0x102
L0013EA94:
    beql s0, v0, L0013EAAC
    lw v0, 0x34(s1)
    addiu v0, zero, 0x136
    bnel s0, v0, L0013EAB4
    daddu v0, s0, zero
    lw v0, 0x34(s1)
L0013EAAC:
    sw v0, 0x18(s1)
    daddu v0, s0, zero
L0013EAB4:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

