/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00518EE0(void);
extern "C" void func_0051CAF0(void);
extern "C" void func_00530030(void);
extern "C" void func_005300E0(void);
extern "C" void func_00530400(void);
extern "C" void func_00530520(void);
extern "C" void func_00530600(void);
extern "C" void func_005308A0(void);
extern "C" void func_00530960(void);
extern "C" void func_00530AB0(void);
extern "C" void func_00530D40(void);
#pragma schedule off
extern "C" asm void func_00530E80(void) {
    addiu sp, sp, -0xE0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    daddu s7, a2, zero
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    sw a3, 0xD0(sp)
    lw v1, 0x10(a0)
    mov.s $f20, $f12
    lw s1, 0x14(a1)
    lw s2, 0x14(a0)
    sw a0, 0xD4(sp)
    blez v1, L005315E0
    sw zero, 0xCC(sp)
    daddu v1, a3, zero
    daddu s6, s1, zero
    sw v1, 0xB0(sp)
L00530EE4:
    lw v1, 0xD0(sp)
    beqz v1, L00530F08
    nop
    lw v1, 0xB0(sp)
    lw a0, 0x0(v1)
    addiu v1, zero, 0x1
    beq a0, v1, L005315B0
    nop
    nop
L00530F08:
    lw s4, 0xCC(sp)
    lw a0, 0xC(s7)
    daddu v1, s4, zero
    slt at, v1, a0
    beqz at, L005315B0
    nop
    sll a0, v1, 2
    addu v1, a0, v1
    sll fp, v1, 3
    nop
L00530F30:
    lw v1, 0x10(s7)
    lui a0, 0x1E0
    addu s3, v1, fp
    lw v1, 0x0(s3)
    and a0, v1, a0
    beqz a0, L00530F70
    nop
    lh a0, 0x8(s3)
    slt at, s5, a0
    beqz at, L00530F68
    nop
    b L005315B0
    sw s4, 0xCC(sp)
    nop
L00530F68:
    b L00530F88
    nop
L00530F70:
    lw a0, 0x8(s3)
    slt at, s5, a0
    beqz at, L00530F88
    nop
    b L005315B0
    sw s4, 0xCC(sp)
L00530F88:
    bne s5, a0, L00531598
    nop
    lwc1 $f0, 0xC(s3)
    c.le.s $f0, $f20
    bc1f L00531598
    nop
    lw a0, 0x0(s7)
    lui a2, 0x2
    and a0, a0, a2
    beqz a0, L00530FC8
    lw a1, 0x4(s3)
    lwc1 $f0, 0x10(s3)
    c.eq.s $f20, $f0
    bc1f L00530FC8
    nop
    daddu a1, a2, zero
L00530FC8:
    lwc1 $f0, 0x10(s3)
    c.le.s $f20, $f0
    bc1f L005311E8
    nop
    lwc1 $f12, 0x14(s3)
    addiu a0, sp, 0xDC
    lwc1 $f13, 0x18(s3)
    jal func_00518EE0
    mov.s $f14, $f20
    beqz v0, L00531598
    nop
    lw v1, 0x0(s3)
    andi a0, v1, 0x100
    beqz a0, L00531070
    nop
    lw a2, 0x4(s3)
    lw s0, 0x4(s2)
    addiu v1, zero, 0x4
    lw a0, 0x24(s3)
    lw a1, 0x1C(s3)
    andi a2, a2, 0xE77
    beq a2, v1, L00531030
    lwc1 $f12, 0xDC(sp)
    b L00531598
    nop
    nop
L00531030:
    jal func_0051CAF0
    addiu a2, sp, 0xD8
    lw v1, 0xD8(sp)
    beqz v1, L00531058
    nop
    lw v1, 0x40(s0)
    ori v1, v1, 0x10
    b L00531598
    sw v1, 0x40(s0)
    nop
L00531058:
    lw a0, 0x40(s0)
    addiu v1, zero, -0x11
    and v1, a0, v1
    b L00531598
    sw v1, 0x40(s0)
    nop
L00531070:
    andi a0, v1, 0xE00
    beqz a0, L00531098
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_005300E0
    daddu a0, s2, zero
    b L00531598
    nop
    nop
L00531098:
    andi a0, v1, 0x1000
    beqz a0, L005310C0
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_00530400
    daddu a0, s2, zero
    b L00531598
    nop
    nop
L005310C0:
    andi a0, v1, 0xE000
    bnez a0, L00531598
    nop
    lui a0, 0x1
    and a0, v1, a0
    beqz a0, L005310F8
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_00530520
    daddu a0, s2, zero
    b L00531598
    nop
    nop
L005310F8:
    lui a0, 0x2
    and a0, v1, a0
    bnez a0, L00531598
    nop
    lui a0, 0x1C
    and a0, v1, a0
    beqz a0, L00531148
    nop
    lw v1, 0x4(s2)
    lw v1, 0x40(v1)
    andi v1, v1, 0x8
    bnez v1, L00531598
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_00530600
    daddu a0, s2, zero
    b L00531598
    nop
    nop
L00531148:
    lui a0, 0x20
    and a0, v1, a0
    beqz a0, L00531170
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_005308A0
    daddu a0, s2, zero
    b L00531598
    nop
L00531170:
    lui a0, 0x40
    and a0, v1, a0
    beqz a0, L00531198
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_00530960
    daddu a0, s2, zero
    b L00531598
    nop
L00531198:
    lui a0, 0x180
    and a0, v1, a0
    beqz a0, L005311C0
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_00530AB0
    daddu a0, s2, zero
    b L00531598
    nop
L005311C0:
    lui a0, 0xC
    and v1, v1, a0
    beqz v1, L00531598
    nop
    lwc1 $f12, 0xDC(sp)
    daddu a1, s3, zero
    jal func_00530D40
    daddu a0, s2, zero
    b L00531598
    nop
L005311E8:
    lui a2, 0x1
    and a0, a1, a2
    beqz a0, L00531598
    nop
    andi a0, v1, 0x100
    beqz a0, L00531240
    nop
    lw v1, 0x4(s1)
    lw v1, 0x40(v1)
    andi v1, v1, 0x10
    beqz v1, L00531228
    lw a1, 0x4(s2)
    lw v1, 0x40(a1)
    ori v1, v1, 0x10
    b L00531598
    sw v1, 0x40(a1)
L00531228:
    lw a0, 0x40(a1)
    addiu v1, zero, -0x11
    and v1, a0, v1
    b L00531598
    sw v1, 0x40(a1)
    nop
L00531240:
    andi a0, v1, 0xE00
    beqz a0, L00531308
    nop
    lw a2, 0x4(s2)
    lui v1, 0x4000
    lw a1, 0x4(s1)
    lw a0, 0x40(a2)
    or v1, a0, v1
    sw v1, 0x40(a2)
    andi v1, v1, 0x8
    beqz v1, L00531290
    nop
    lwc1 $f0, 0x10(a1)
    swc1 $f0, 0x10(a2)
    lwc1 $f0, 0x14(a1)
    swc1 $f0, 0x14(a2)
    lwc1 $f0, 0x18(a1)
    b L005312A8
    swc1 $f0, 0x18(a2)
    nop
L00531290:
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(a2)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0x4(a2)
    lwc1 $f0, 0x8(a1)
    swc1 $f0, 0x8(a2)
L005312A8:
    lw a0, 0x0(s2)
    addiu v1, zero, 0x800
    bne a0, v1, L00531598
    nop
    lw v1, 0xB0(a2)
    andi v1, v1, 0x8
    beqz v1, L005312E8
    nop
    lwc1 $f0, 0x80(a1)
    swc1 $f0, 0x80(a2)
    lwc1 $f0, 0x84(a1)
    swc1 $f0, 0x84(a2)
    lwc1 $f0, 0x88(a1)
    b L00531598
    swc1 $f0, 0x88(a2)
    nop
L005312E8:
    lwc1 $f0, 0x70(a1)
    swc1 $f0, 0x70(a2)
    lwc1 $f0, 0x74(a1)
    swc1 $f0, 0x74(a2)
    lwc1 $f0, 0x78(a1)
    b L00531598
    swc1 $f0, 0x78(a2)
    nop
L00531308:
    andi a0, v1, 0x1000
    beqz a0, L00531370
    nop
    lw a2, 0x4(s2)
    lui v1, 0x4300
    mtc1 v1, $f0
    lw a1, 0x4(s1)
    lui a0, 0x4000
    lw v1, 0x40(a2)
    or v1, v1, a0
    sw v1, 0x40(a2)
    lwc1 $f1, 0x1C(a1)
    c.eq.s $f0, $f1
    bc1t L00531358
    swc1 $f1, 0x1C(a2)
    lw v1, 0x44(a2)
    ori v1, v1, 0x40
    b L00531598
    sw v1, 0x44(a2)
    nop
L00531358:
    lw a0, 0x44(a2)
    addiu v1, zero, -0x41
    and v1, a0, v1
    b L00531598
    sw v1, 0x44(a2)
    nop
L00531370:
    andi a0, v1, 0xE000
    bnez a0, L00531598
    nop
    and a0, v1, a2
    beqz a0, L005313B0
    nop
    lw a2, 0x4(s2)
    lui v1, 0x4000
    lw a1, 0x4(s1)
    lw a0, 0x40(a2)
    or v1, a0, v1
    sw v1, 0x40(a2)
    lwc1 $f0, 0xC(a1)
    b L00531598
    swc1 $f0, 0xC(a2)
    nop
L005313B0:
    lui a0, 0x2
    and a0, v1, a0
    bnez a0, L00531598
    nop
    lui a0, 0x1C
    and a0, v1, a0
    beqz a0, L00531438
    nop
    lw a2, 0x4(s2)
    lw a0, 0x40(a2)
    andi v1, a0, 0x8
    bnez v1, L00531598
    nop
    lw a1, 0x4(s1)
    lui v1, 0x4000
    or a0, a0, v1
    addiu v1, zero, 0x800
    sw a0, 0x40(a2)
    lwc1 $f0, 0x10(a1)
    swc1 $f0, 0x10(a2)
    lwc1 $f0, 0x14(a1)
    swc1 $f0, 0x14(a2)
    lwc1 $f0, 0x18(a1)
    swc1 $f0, 0x18(a2)
    lw a0, 0x0(s2)
    bne a0, v1, L00531598
    nop
    lwc1 $f0, 0xF0(a1)
    swc1 $f0, 0xF0(a2)
    lwc1 $f0, 0xF4(a1)
    swc1 $f0, 0xF4(a2)
    lwc1 $f0, 0xF8(a1)
    b L00531598
    swc1 $f0, 0xF8(a2)
L00531438:
    lui a0, 0x20
    and a0, v1, a0
    beqz a0, L005314C8
    nop
    lw a0, 0x0(s2)
    addiu v1, zero, 0x800
    beq a0, v1, L00531490
    nop
    addiu v1, zero, 0x400
    beq a0, v1, L00531470
    nop
    b L00531598
    nop
    nop
L00531470:
    lh v1, 0xA(s3)
    bgtz v1, L00531598
    nop
    lw a0, 0x4(s1)
    lw v1, 0x4(s2)
    lhu a0, 0x56(a0)
    b L00531598
    sh a0, 0x56(v1)
L00531490:
    lh a1, 0xA(s3)
    slti at, a1, 0x2
    beqz at, L00531598
    nop
    sll v1, a1, 3
    lw a0, 0x4(s1)
    subu a1, v1, a1
    sll a1, a1, 4
    lw v1, 0x4(s2)
    addu a0, a0, a1
    lhu a0, 0x56(a0)
    addu v1, v1, a1
    b L00531598
    sh a0, 0x56(v1)
L005314C8:
    lui a0, 0x40
    and a0, v1, a0
    beqz a0, L00531550
    nop
    lw a0, 0x0(s2)
    addiu v1, zero, 0x800
    beq a0, v1, L00531500
    nop
    addiu v1, zero, 0x400
    beq a0, v1, L00531598
    nop
    b L00531538
    nop
    nop
L00531500:
    lh a1, 0xA(s3)
    addiu v1, zero, 0x1
    bne a1, v1, L00531598
    nop
    sll v1, a1, 3
    lw a0, 0x4(s1)
    subu a1, v1, a1
    sll a1, a1, 4
    lw v1, 0x4(s2)
    addu a0, a0, a1
    lwc1 $f0, 0x1C(a0)
    addu v1, v1, a1
    swc1 $f0, 0x1C(v1)
    nop
L00531538:
    lw a1, 0x4(s2)
    lui v1, 0x4000
    lw a0, 0x40(a1)
    or v1, a0, v1
    b L00531598
    sw v1, 0x40(a1)
L00531550:
    lui a0, 0x180
    and a0, v1, a0
    beqz a0, L00531578
    nop
    daddu a2, s3, zero
    daddu a0, s2, zero
    jal func_00530030
    daddu a1, s6, zero
    b L00531598
    nop
L00531578:
    lui a0, 0xC
    and v1, v1, a0
    beqz v1, L00531598
    nop
    lw a0, 0x4(s1)
    lw v1, 0x4(s2)
    lw a0, 0x4C(a0)
    sw a0, 0x4C(v1)
L00531598:
    lw v1, 0xC(s7)
    addiu s4, s4, 0x1
    slt v1, s4, v1
    bnez v1, L00530F30
    addiu fp, fp, 0x28
    nop
L005315B0:
    lw v1, 0xB0(sp)
    addiu s5, s5, 0x1
    addiu s2, s2, 0x8
    addiu s1, s1, 0x8
    addiu v1, v1, 0x4
    sw v1, 0xB0(sp)
    lw v1, 0xD4(sp)
    lw v1, 0x10(v1)
    slt v1, s5, v1
    bnez v1, L00530EE4
    addiu s6, s6, 0x8
    nop
L005315E0:
    ld ra, 0xA0(sp)
    lq fp, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

