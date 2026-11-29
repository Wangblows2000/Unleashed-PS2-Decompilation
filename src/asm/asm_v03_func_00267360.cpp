/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00267660(void);
#pragma schedule off
extern "C" asm void func_00267360(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    sq s1, 0x10(sp)
    daddu s2, t1, zero
    sq s0, 0x0(sp)
    daddu s1, t2, zero
    lw v0, 0x0(a0)
    lbu a0, 0x47(a0)
    lwc1 $f2, 0x1384(v0)
    lw v1, 0x1388(v0)
    xori a0, a0, 0x1
    lw v0, 0x1380(v0)
    sltiu a0, a0, 0x1
    beqz a0, L002673D8
    daddu s0, t3, zero
    sw zero, 0x68(sp)
    mtc1 zero, $f12
    sw zero, 0x70(sp)
    daddu a2, zero, zero
    sw zero, 0x78(sp)
    daddu s3, zero, zero
    sw zero, 0x80(sp)
    daddu s2, zero, zero
    daddu s1, zero, zero
    daddu s0, zero, zero
L002673D8:
    lw a0, 0x10(s4)
    blezl a0, L002673F4
    mov.s $f1, $f2
    lui a0, 0x3E80
    mtc1 a0, $f0
    nop
    add.s $f1, $f0, $f2
L002673F4:
    mul.s $f0, $f2, $f2
    addiu a0, zero, -0x2
    swc1 $f12, 0x5C(s4)
    sw zero, 0x30(s4)
    c.le.s $f12, $f0
    lw a3, 0x19C(s4)
    sll a3, a3, 1
    and a0, a3, a0
    sw a3, 0x19C(s4)
    bc1t L00267588
    sw a0, 0x19C(s4)
    addiu a0, zero, 0x1
    addiu t0, zero, 0x7
    sw a0, 0x2C(s4)
L0026742C:
    sll a0, t0, 2
    addu a3, s4, a0
    addiu t0, t0, -0x1
    lw a0, 0x8C(a3)
    sw a0, 0x90(a3)
    bgtz t0, L0026742C
    nop
    mul.s $f0, $f1, $f1
    lw a0, 0x8C(s4)
    sw a0, 0x90(s4)
    c.le.s $f12, $f0
    bc1t L00267530
    sw a1, 0x8C(s4)
    lw a0, 0x19C(s4)
    ori a0, a0, 0x1
    sw a0, 0x19C(s4)
    lw a0, 0x10(s4)
    blezl a0, L0026753C
    sw zero, 0x10(s4)
    slt at, v1, a0
    bnez at, L00267524
    nop
    lw a1, 0x8C(s4)
    lw a0, 0x94(s4)
    subu a0, a1, a0
    andi a1, a0, 0xFFFF
    slt a0, a1, v0
    bnel a0, zero, L002674B8
    lw v0, 0x19C(s4)
    lui a0, 0x1
    subu v0, a0, v0
    slt at, v0, a1
    beqz at, L00267524
    nop
    lw v0, 0x19C(s4)
L002674B8:
    andi v0, v0, 0x2
    bnez v0, L00267524
    nop
    addiu v0, zero, 0x20
    addiu t2, zero, 0x2
    subu t0, v0, v1
    b L00267518
    addiu a1, zero, 0x1
L002674D8:
    sllv v0, a1, t2
    and v0, a3, v0
    beql v0, zero, L00267518
    addiu t2, t2, 0x1
    addiu t1, t2, 0x1
    b L00267508
    addu a0, t2, v1
L002674F4:
    and v0, a3, v0
    bnel v0, zero, L00267508
    addiu t1, t1, 0x1
    b L00267514
    sw a1, 0x30(s4)
L00267508:
    sltu v0, t1, a0
    bnel v0, zero, L002674F4
    sllv v0, a1, t1
L00267514:
    addiu t2, t2, 0x1
L00267518:
    sltu v0, t2, t0
    bnel v0, zero, L002674D8
    lw a3, 0x19C(s4)
L00267524:
    sw zero, 0x10(s4)
    b L0026753C
    nop
L00267530:
    lw v0, 0x10(s4)
    addiu v0, v0, 0x1
    sw v0, 0x10(s4)
L0026753C:
    addiu a0, zero, 0x1F
L00267540:
    sll v0, a0, 2
    addu v1, s4, v0
    addiu a0, a0, -0x1
    lw v0, 0xAC(v1)
    sw v0, 0xB0(v1)
    bgtz a0, L00267540
    nop
    lw v1, 0x8C(s4)
    lw v0, 0x94(s4)
    subu v0, v1, v0
    andi v1, v0, 0xFFFF
    andi v0, v1, 0x8000
    beqz v0, L0026759C
    sw v1, 0xB0(s4)
    addiu v0, v1, -0x8000
    addiu v0, v0, -0x8000
    b L0026759C
    sw v0, 0xB0(s4)
L00267588:
    sw zero, 0x2C(s4)
    lw v0, 0x10(s4)
    addiu v0, v0, 0x1
    sw v0, 0x10(s4)
    sw zero, 0xB0(s4)
L0026759C:
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x34
    daddu a2, s3, zero
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x35
    daddu a2, s2, zero
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x36
    daddu a2, s1, zero
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x38
    daddu a2, s0, zero
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x39
    lw a2, 0x60(sp)
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x3A
    lw a2, 0x68(sp)
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x3B
    lw a2, 0x70(sp)
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x3C
    lw a2, 0x78(sp)
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x3D
    lw a2, 0x80(sp)
    daddu a0, s4, zero
    jal func_00267660
    addiu a1, s4, 0x3E
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

