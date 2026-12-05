/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0051F4C0(void);
#pragma schedule off
extern "C" asm void func_0051F680(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    jal func_0051F4C0
    daddu a1, s2, zero
    andi a0, s2, 0x13F
    addiu v1, zero, 0x20
    beql a0, v1, L005200AC
    lwc1 $f0, 0x14(s0)
    addiu v1, zero, 0x10
    beql a0, v1, L0051FEA8
    lwc1 $f0, 0x14(s0)
    addiu v1, zero, 0x8
    beql a0, v1, L0051FC90
    lwc1 $f0, 0x14(s0)
    addiu v1, zero, 0x4
    beql a0, v1, L0051FA8C
    lwc1 $f0, 0x14(s0)
    addiu v1, zero, 0x100
    beql a0, v1, L0051F9BC
    lwc1 $f3, 0xC(s0)
    addiu v1, zero, 0x2
    beql a0, v1, L0051F844
    lwc1 $f0, 0x14(s0)
    addiu v1, zero, 0x1
    beql a0, v1, L0051F708
    lwc1 $f0, 0x14(s0)
    b L005202C4
    ld ra, 0x30(sp)
L0051F708:
    slti at, s1, 0x8
    beql at, zero, L0051F774
    lwc1 $f3, 0xC(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x2C(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x24(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x28(v1)
    lwc1 $f3, 0xC(s0)
L0051F774:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L0051F7CC
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L0051F7CC:
    slti at, s1, 0x8
    beqz at, L0051F808
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L0051F800
    addu v1, v1, a0
    mov.s $f1, $f0
L0051F800:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L0051F808:
    slti at, s1, 0x8
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0x18(s0)
    beqz at, L005202C0
    lwc1 $f2, 0x20(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x30(v1)
    swc1 $f1, 0x34(v1)
    b L005202C0
    swc1 $f2, 0x38(v1)
L0051F844:
    slti at, s1, 0x8
    beql at, zero, L0051F8B0
    lwc1 $f3, 0xC(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x2C(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x24(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x28(v1)
    lwc1 $f3, 0xC(s0)
L0051F8B0:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L0051F908
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L0051F908:
    slti at, s1, 0x8
    beqz at, L0051F944
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L0051F93C
    addu v1, v1, a0
    mov.s $f1, $f0
L0051F93C:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L0051F944:
    slti at, s1, 0x8
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0x18(s0)
    beqz at, L0051F97C
    lwc1 $f2, 0x20(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x3C(v1)
    swc1 $f1, 0x40(v1)
    swc1 $f2, 0x44(v1)
L0051F97C:
    slti at, s1, 0x8
    lwc1 $f0, 0x24(s0)
    beqz at, L005202C0
    lwc1 $f1, 0x28(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DF4
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF0
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    b L005202C0
    swc1 $f1, 0x0(v1)
L0051F9BC:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L0051FA14
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L0051FA14:
    slti at, s1, 0x8
    beqz at, L0051FA50
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L0051FA48
    addu v1, v1, a0
    mov.s $f1, $f0
L0051FA48:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L0051FA50:
    slti at, s1, 0x8
    lwc1 $f1, 0x18(s0)
    lwc1 $f0, 0x14(s0)
    beqz at, L005202C0
    lwc1 $f2, 0x1C(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x30(v1)
    swc1 $f1, 0x34(v1)
    b L005202C0
    swc1 $f2, 0x38(v1)
L0051FA8C:
    slti at, s1, 0x8
    beql at, zero, L0051FAF8
    lwc1 $f3, 0xC(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x2C(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x24(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x28(v1)
    lwc1 $f3, 0xC(s0)
L0051FAF8:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L0051FB50
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L0051FB50:
    slti at, s1, 0x8
    beqz at, L0051FB8C
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L0051FB84
    addu v1, v1, a0
    mov.s $f1, $f0
L0051FB84:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L0051FB8C:
    slti at, s1, 0x8
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0x18(s0)
    beqz at, L0051FBC4
    lwc1 $f2, 0x20(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x3C(v1)
    swc1 $f1, 0x40(v1)
    swc1 $f2, 0x44(v1)
L0051FBC4:
    slti at, s1, 0x8
    lwc1 $f1, 0x28(s0)
    lwc1 $f0, 0x24(s0)
    beqz at, L0051FC14
    lwc1 $f2, 0x2C(s0)
    sll v1, s1, 5
    lui a1, 0x8A
    addu v1, v1, s1
    lui a0, 0x8A
    sll a2, v1, 2
    addiu a1, a1, -0x3E28
    addiu a0, a0, -0x3E24
    lui v1, 0x8A
    addu a1, a1, a2
    addiu v1, v1, -0x3E20
    addu a0, a0, a2
    addu v1, v1, a2
    swc1 $f0, 0x0(a1)
    swc1 $f1, 0x0(a0)
    swc1 $f2, 0x0(v1)
L0051FC14:
    slti at, s1, 0x8
    lw a2, 0x30(s0)
    beqz at, L0051FC50
    lw a3, 0x34(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3E00
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DFE
    addu a0, a0, a1
    addu v1, v1, a1
    sh a2, 0x0(a0)
    sh a3, 0x0(v1)
L0051FC50:
    slti at, s1, 0x8
    lwc1 $f0, 0x38(s0)
    beqz at, L005202C0
    lwc1 $f1, 0x3C(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DF4
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF0
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    b L005202C0
    swc1 $f1, 0x0(v1)
L0051FC90:
    slti at, s1, 0x8
    beql at, zero, L0051FCFC
    lwc1 $f3, 0xC(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x2C(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x24(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x28(v1)
    lwc1 $f3, 0xC(s0)
L0051FCFC:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L0051FD54
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L0051FD54:
    slti at, s1, 0x8
    beqz at, L0051FD90
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L0051FD88
    addu v1, v1, a0
    mov.s $f1, $f0
L0051FD88:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L0051FD90:
    slti at, s1, 0x8
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0x18(s0)
    beqz at, L0051FDC8
    lwc1 $f2, 0x20(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x3C(v1)
    swc1 $f1, 0x40(v1)
    swc1 $f2, 0x44(v1)
L0051FDC8:
    slti at, s1, 0x8
    lw t2, 0x2C(s0)
    lw t1, 0x28(s0)
    lw t0, 0x24(s0)
    beqz at, L0051FE2C
    lw t3, 0x30(s0)
    sll v1, s1, 5
    lui a1, 0x8A
    addu v1, v1, s1
    lui a0, 0x8A
    sll a3, v1, 2
    addiu a1, a1, -0x3E04
    lui v1, 0x8A
    addu a2, a1, a3
    addiu a0, a0, -0x3E10
    addiu v1, v1, -0x3E0C
    addu a1, a0, a3
    sw t0, 0x0(a2)
    addu a0, v1, a3
    sw t1, 0x0(a1)
    lui v1, 0x8A
    sw t2, 0x0(a0)
    addiu v1, v1, -0x3E08
    addu v1, v1, a3
    sw t3, 0x0(v1)
L0051FE2C:
    slti at, s1, 0x8
    lw a2, 0x34(s0)
    beqz at, L0051FE68
    lw a3, 0x38(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3E00
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DFE
    addu a0, a0, a1
    addu v1, v1, a1
    sh a2, 0x0(a0)
    sh a3, 0x0(v1)
L0051FE68:
    slti at, s1, 0x8
    lwc1 $f0, 0x3C(s0)
    beqz at, L005202C0
    lwc1 $f1, 0x40(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DF4
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF0
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    b L005202C0
    swc1 $f1, 0x0(v1)
L0051FEA8:
    slti at, s1, 0x8
    beql at, zero, L0051FF14
    lwc1 $f3, 0xC(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x2C(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x24(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x28(v1)
    lwc1 $f3, 0xC(s0)
L0051FF14:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L0051FF6C
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L0051FF6C:
    slti at, s1, 0x8
    beqz at, L0051FFA8
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L0051FFA0
    addu v1, v1, a0
    mov.s $f1, $f0
L0051FFA0:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L0051FFA8:
    slti at, s1, 0x8
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0x18(s0)
    beqz at, L0051FFE0
    lwc1 $f2, 0x20(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x3C(v1)
    swc1 $f1, 0x40(v1)
    swc1 $f2, 0x44(v1)
L0051FFE0:
    slti at, s1, 0x8
    lwc1 $f1, 0x28(s0)
    lwc1 $f0, 0x24(s0)
    beqz at, L00520030
    lwc1 $f2, 0x2C(s0)
    sll v1, s1, 5
    lui a1, 0x8A
    addu v1, v1, s1
    lui a0, 0x8A
    sll a2, v1, 2
    addiu a1, a1, -0x3E28
    addiu a0, a0, -0x3E24
    lui v1, 0x8A
    addu a1, a1, a2
    addiu v1, v1, -0x3E20
    addu a0, a0, a2
    addu v1, v1, a2
    swc1 $f0, 0x0(a1)
    swc1 $f1, 0x0(a0)
    swc1 $f2, 0x0(v1)
L00520030:
    slti at, s1, 0x8
    lwc1 $f0, 0x30(s0)
    beqz at, L0052006C
    lwc1 $f1, 0x34(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DFC
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF8
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    swc1 $f1, 0x0(v1)
L0052006C:
    slti at, s1, 0x8
    lwc1 $f0, 0x38(s0)
    beqz at, L005202C0
    lwc1 $f1, 0x3C(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DF4
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF0
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    b L005202C0
    swc1 $f1, 0x0(v1)
L005200AC:
    slti at, s1, 0x8
    beql at, zero, L00520118
    lwc1 $f3, 0xC(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x2C(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x24(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x28(v1)
    lwc1 $f3, 0xC(s0)
L00520118:
    slti at, s1, 0x8
    lwc1 $f1, 0x4(s0)
    beqz at, L00520170
    lwc1 $f2, 0x8(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f1, 0xC(v1)
    swc1 $f2, 0x10(v1)
    swc1 $f3, 0x14(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x20(v1)
    lwc1 $f0, 0x2C(v1)
    mul.s $f0, $f3, $f0
    swc1 $f0, 0x24(v1)
L00520170:
    slti at, s1, 0x8
    beqz at, L005201AC
    lwc1 $f1, 0x10(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    mtc1 zero, $f0
    addu a0, a0, s1
    c.lt.s $f1, $f0
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    bc1f L005201A4
    addu v1, v1, a0
    mov.s $f1, $f0
L005201A4:
    swc1 $f1, 0x18(v1)
    swc1 $f1, 0x28(v1)
L005201AC:
    slti at, s1, 0x8
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0x18(s0)
    beqz at, L005201E4
    lwc1 $f2, 0x20(s0)
    sll a0, s1, 5
    lui v1, 0x8A
    addu a0, a0, s1
    addiu v1, v1, -0x3E70
    sll a0, a0, 2
    addu v1, v1, a0
    swc1 $f0, 0x3C(v1)
    swc1 $f1, 0x40(v1)
    swc1 $f2, 0x44(v1)
L005201E4:
    slti at, s1, 0x8
    lw t2, 0x2C(s0)
    lw t1, 0x28(s0)
    lw t0, 0x24(s0)
    beqz at, L00520248
    lw t3, 0x30(s0)
    sll v1, s1, 5
    lui a1, 0x8A
    addu v1, v1, s1
    lui a0, 0x8A
    sll a3, v1, 2
    addiu a1, a1, -0x3E04
    lui v1, 0x8A
    addu a2, a1, a3
    addiu a0, a0, -0x3E10
    addiu v1, v1, -0x3E0C
    addu a1, a0, a3
    sw t0, 0x0(a2)
    addu a0, v1, a3
    sw t1, 0x0(a1)
    lui v1, 0x8A
    sw t2, 0x0(a0)
    addiu v1, v1, -0x3E08
    addu v1, v1, a3
    sw t3, 0x0(v1)
L00520248:
    slti at, s1, 0x8
    lwc1 $f0, 0x34(s0)
    beqz at, L00520284
    lwc1 $f1, 0x38(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DFC
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF8
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    swc1 $f1, 0x0(v1)
L00520284:
    slti at, s1, 0x8
    lwc1 $f0, 0x3C(s0)
    beqz at, L005202C0
    lwc1 $f1, 0x40(s0)
    sll v1, s1, 5
    lui a0, 0x8A
    addu a1, v1, s1
    addiu a0, a0, -0x3DF4
    lui v1, 0x8A
    sll a1, a1, 2
    addiu v1, v1, -0x3DF0
    addu a0, a0, a1
    addu v1, v1, a1
    swc1 $f0, 0x0(a0)
    swc1 $f1, 0x0(v1)
L005202C0:
    ld ra, 0x30(sp)
L005202C4:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

