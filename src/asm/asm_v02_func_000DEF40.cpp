/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DECA0(void);
extern "C" void func_000DF220(void);
extern "C" void func_00525A30(void);
extern "C" void func_005265A0(void);
#pragma schedule off
extern "C" asm void func_000DEF40(void) {
    addiu sp, sp, -0x190
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz a2, L000DEFA8
    daddu s0, a1, zero
    lui a1, 0x88
    daddu t0, zero, zero
    addiu a1, a1, -0x3D90
L000DEF78:
    sll v1, t0, 3
    addu a3, a2, v1
    addu a0, a1, v1
    lwc1 $f0, 0x0(a3)
    addiu t0, t0, 0x1
    slti v1, t0, 0x4
    swc1 $f0, 0x0(a0)
    lwc1 $f0, 0x4(a3)
    bnez v1, L000DEF78
    swc1 $f0, 0x4(a0)
    b L000DEFE0
    lw a0, -0x52B4(gp)
L000DEFA8:
    daddu s2, zero, zero
L000DEFAC:
    lui v0, 0x88
    sll v1, s2, 3
    addiu v0, v0, -0x3D90
    addu a0, v0, v1
    lui v0, 0x7A
    addiu v0, v0, 0x6CE0
    jal func_000DF220
    addu a1, v0, v1
    addiu s2, s2, 0x1
    slti v1, s2, 0x4
    bnez v1, L000DEFAC
    nop
    lw a0, -0x52B4(gp)
L000DEFE0:
    lui v1, 0x3000
    and a0, a0, v1
    beql a0, v1, L000DF174
    lbu v0, 0x0(s0)
    lui v1, 0x1000
    beql a0, v1, L000DF100
    lbu v0, 0x0(s0)
    lui v1, 0x2000
    beql a0, v1, L000DF080
    lbu v0, 0x0(s0)
    beql a0, zero, L000DF018
    lbu v0, 0x0(s0)
    b L000DF1FC
    ld ra, 0x60(sp)
L000DF018:
    addiu s3, sp, 0x150
    lbu a0, 0x1(s0)
    daddu s2, zero, zero
    lbu v1, 0x2(s0)
    sll a1, v0, 24
    sll a0, a0, 16
    lbu v0, 0x3(s0)
    or a0, a1, a0
    sll v1, v1, 8
    or v1, v1, a0
    or s0, v0, v1
L000DF044:
    daddu a0, s3, zero
    jal func_000DECA0
    daddu a1, s1, zero
    addiu s2, s2, 0x1
    sw s0, 0xC(s3)
    slti v0, s2, 0x4
    addiu s3, s3, 0x10
    bnez v0, L000DF044
    addiu s1, s1, 0xC
    addiu a0, zero, 0x1
    addiu a1, sp, 0x150
    jal func_005265A0
    addiu a2, zero, 0x4
    b L000DF1F8
    nop
L000DF080:
    lui s3, 0x88
    lbu a0, 0x1(s0)
    addiu s4, sp, 0xF0
    lbu v1, 0x2(s0)
    addiu s3, s3, -0x3D90
    sll a1, v0, 24
    daddu s2, zero, zero
    sll a0, a0, 16
    lbu v0, 0x3(s0)
    or a0, a1, a0
    sll v1, v1, 8
    or v1, v1, a0
    or s0, v0, v1
L000DF0B4:
    daddu a0, s4, zero
    jal func_000DECA0
    daddu a1, s1, zero
    addiu a0, s4, 0x10
    daddu a1, s3, zero
    jal func_000DF220
    sw s0, 0xC(s4)
    addiu s2, s2, 0x1
    addiu s4, s4, 0x18
    slti v0, s2, 0x4
    addiu s3, s3, 0x8
    bnez v0, L000DF0B4
    addiu s1, s1, 0xC
    addiu a0, zero, 0x1
    addiu a1, sp, 0xF0
    jal func_005265A0
    addiu a2, zero, 0x4
    b L000DF1F8
    nop
L000DF100:
    daddu t0, s1, zero
    lbu a0, 0x1(s0)
    addiu a3, sp, 0xC0
    lbu v1, 0x2(s0)
    daddu a2, zero, zero
    sll a1, v0, 24
    sll a0, a0, 16
    lbu v0, 0x3(s0)
    or a0, a1, a0
    sll v1, v1, 8
    or v1, v1, a0
    or v1, v0, v1
L000DF130:
    lwc1 $f0, 0x0(t0)
    addiu a2, a2, 0x1
    slti v0, a2, 0x4
    swc1 $f0, 0x0(a3)
    lwc1 $f0, 0x4(t0)
    swc1 $f0, 0x4(a3)
    addiu t0, t0, 0xC
    sw v1, 0x8(a3)
    bnez v0, L000DF130
    addiu a3, a3, 0xC
    lwc1 $f12, 0x8(s1)
    addiu a0, zero, 0x1
    addiu a1, sp, 0xC0
    jal func_00525A30
    addiu a2, zero, 0x4
    b L000DF1F8
    nop
L000DF174:
    lui s3, 0x88
    lbu a0, 0x1(s0)
    daddu s5, s1, zero
    lbu v1, 0x2(s0)
    addiu s4, sp, 0x70
    sll a1, v0, 24
    addiu s3, s3, -0x3D90
    sll a0, a0, 16
    lbu v0, 0x3(s0)
    or a0, a1, a0
    sll v1, v1, 8
    or v1, v1, a0
    daddu s2, zero, zero
    or s0, v0, v1
L000DF1AC:
    lwc1 $f0, 0x0(s5)
    addiu a0, s4, 0xC
    daddu a1, s3, zero
    swc1 $f0, 0x0(s4)
    lwc1 $f0, 0x4(s5)
    swc1 $f0, 0x4(s4)
    jal func_000DF220
    sw s0, 0x8(s4)
    addiu s2, s2, 0x1
    addiu s4, s4, 0x14
    slti v0, s2, 0x4
    addiu s3, s3, 0x8
    bnez v0, L000DF1AC
    addiu s5, s5, 0xC
    lwc1 $f12, 0x8(s1)
    addiu a0, zero, 0x1
    addiu a1, sp, 0x70
    jal func_00525A30
    addiu a2, zero, 0x4
L000DF1F8:
    ld ra, 0x60(sp)
L000DF1FC:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

