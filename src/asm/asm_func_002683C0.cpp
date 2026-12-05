/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0016F6D0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_00249620(void);
extern "C" void func_0024A760(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C0F0(void);
extern "C" void func_0024C2B0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C400(void);
extern "C" void func_0024E9D0(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_002676B0(void);
extern "C" void func_00272930(void);
extern "C" void func_00272B20(void);
extern "C" void func_00272F40(void);
extern "C" void func_00273030(void);
extern "C" void func_00273170(void);
extern "C" void func_00273300(void);
extern "C" void func_00273890(void);
extern "C" void func_002749B0(void);
extern "C" void func_00274A50(void);
extern "C" void func_00274AF0(void);
extern "C" void func_00274B00(void);
extern "C" void func_00274B80(void);
extern "C" void func_00274CE0(void);
extern "C" void func_003EBC20(void);
extern "C" void func_00516E00(void);
#pragma schedule off
extern "C" asm void func_002683C0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x8(a0)
    lbu s0, 0x4F(a0)
    slti at, v0, 0xA
    beqz at, L00268548
    daddu s1, a1, zero
    lbu v0, 0x37C(s1)
    beqz v0, L0026841C
    nop
    beql s0, zero, L00268414
    lwc1 $f21, 0x12C4(s1)
    lwc1 $f20, 0x12B4(s1)
    b L00268444
    lwc1 $f21, 0x12B0(s1)
L00268414:
    b L00268444
    lwc1 $f20, 0x12C8(s1)
L0026841C:
    beql s0, zero, L00268438
    lwc1 $f1, -0x7EFC(gp)
    lwc1 $f1, -0x7EFC(gp)
    lwc1 $f0, 0x12B0(s1)
    mtc1 zero, $f20
    b L00268444
    mul.s $f21, $f1, $f0
L00268438:
    lwc1 $f0, 0x12C4(s1)
    mtc1 zero, $f20
    mul.s $f21, $f1, $f0
L00268444:
    lw a1, 0x3CC(s1)
    jal func_001FA2C0
    addiu a0, sp, 0xC0
    lui a2, 0x88
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xC0
    jal func_001DA790
    addiu a2, a2, 0xF30
    mov.s $f12, $f20
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0xB0
    lwc1 $f3, 0x148(s2)
    lui v0, 0x85
    lwc1 $f2, 0xA8(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x140(s2)
    addiu a0, sp, 0x90
    lwc1 $f0, 0xA0(sp)
    add.s $f2, $f3, $f2
    sw v0, 0x9C(sp)
    sw zero, 0x94(sp)
    add.s $f0, $f1, $f0
    swc1 $f2, 0x98(sp)
    jal func_001F93B0
    swc1 $f0, 0x90(sp)
    beql s0, zero, L00268504
    mov.s $f12, $f0
    mul.s $f1, $f21, $f21
    c.le.s $f0, $f1
    bc1tl L002684F4
    lwc1 $f0, 0x90(sp)
    jal func_00516E00
    mov.s $f12, $f0
    nop
    nop
    div.s $f1, $f21, $f0
    lwc1 $f0, 0x90(sp)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s2)
    lwc1 $f0, 0x98(sp)
    mul.s $f0, $f0, $f1
    b L00268534
    swc1 $f0, 0x148(s2)
L002684F4:
    swc1 $f0, 0x140(s2)
    lwc1 $f0, 0x98(sp)
    b L00268534
    swc1 $f0, 0x148(s2)
L00268504:
    jal func_00516E00
    nop
    c.le.s $f0, $f21
    bc1tl L00268520
    lwc1 $f1, 0xB0(sp)
    mov.s $f0, $f21
    lwc1 $f1, 0xB0(sp)
L00268520:
    mul.s $f1, $f0, $f1
    swc1 $f1, 0x140(s2)
    lwc1 $f1, 0xB8(sp)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s2)
L00268534:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
L00268548:
    addiu v0, zero, 0x1
    sb v0, 0x37E(s1)
    sb v0, 0x602(s1)
    lwc1 $f1, 0x3DC(s1)
    lwc1 $f0, 0x608(s1)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x608(s1)
    lw v1, 0x8(s2)
    bnez v1, L00268630
    nop
    jal func_0024C400
    daddu a0, s1, zero
    addiu v1, zero, 0x9
    beql v0, v1, L002685BC
    sw zero, 0x14(s2)
    lbu v1, 0x4F(s2)
    addiu v0, zero, 0x1
    bnel v1, v0, L002685AC
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_0024BF30
    daddu a2, zero, zero
    b L002685B8
    nop
L002685AC:
    addiu a1, zero, 0xA5
    jal func_0024BF30
    daddu a2, zero, zero
L002685B8:
    sw zero, 0x14(s2)
L002685BC:
    addiu v0, zero, 0x1
    sw v0, 0x8(s2)
    jal func_002749B0
    addiu a0, s2, 0x1C0
    jal func_001EF220
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_00274AF0
    addiu a0, s2, 0x1C0
    lw v0, 0x3CC(s1)
    addiu a0, s2, 0x1C0
    addiu v0, v0, 0x7FFF
    jal func_00274B00
    addiu a1, v0, 0x1
    lw a1, 0x1E4(s2)
    jal func_001FA2C0
    addiu a0, sp, 0x50
    addiu a0, sp, 0x50
    jal func_001F9D70
    addiu a1, s2, 0x1D0
    addiu a0, s2, 0x1C0
    addiu a1, sp, 0x50
    daddu a2, s1, zero
    jal func_00274B80
    addiu a3, zero, 0x1
    lw v0, 0x2648(s1)
    addiu v0, v0, 0x1
    b L00268828
    sw v0, 0x2648(s1)
L00268630:
    bnel v1, v0, L00268740
    addiu v0, zero, 0xA
    bnel s0, v0, L002686C4
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, 0x4
    addiu a2, zero, 0x6
    addiu a3, zero, 0x5
    jal func_0024C0F0
    daddu t0, zero, zero
    lwc1 $f1, 0x3D8(s1)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L00268690
    swc1 $f0, 0x104(sp)
    swc1 $f0, 0x108(sp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    sub.s $f0, $f0, $f1
    swc1 $f1, 0x104(sp)
    b L002686AC
    swc1 $f0, 0x100(sp)
L00268690:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x100(sp)
    neg.s $f0, $f1
    swc1 $f0, 0x108(sp)
L002686AC:
    daddu a0, s1, zero
    addiu a1, zero, 0x4
    addiu a2, sp, 0x100
    jal func_0024C2B0
    addiu a3, zero, 0x3
    daddu a0, s1, zero
L002686C4:
    jal func_0024C300
    nop
    beql v0, zero, L00268700
    daddu a0, s1, zero
    bnez s0, L002686FC
    nop
    jal func_0024C400
    daddu a0, s1, zero
    addiu a1, zero, 0xA5
    beq v0, a1, L002686FC
    nop
    daddu a0, s1, zero
    jal func_0024BF30
    daddu a2, zero, zero
L002686FC:
    daddu a0, s1, zero
L00268700:
    jal func_001EF220
    nop
    daddu a1, v0, zero
    jal func_00274AF0
    addiu a0, s2, 0x1C0
    lw v0, 0x3CC(s1)
    addiu a0, s2, 0x1C0
    addiu v0, v0, 0x7FFF
    jal func_00274B00
    addiu a1, v0, 0x1
    addiu a0, s2, 0x1C0
    daddu a1, s1, zero
    jal func_00274CE0
    addiu a2, zero, 0x1
    b L0026882C
    lw v0, 0x8(s2)
L00268740:
    bne v1, v0, L00268828
    nop
    lhu v0, 0x438(s1)
    daddu a0, s1, zero
    ori v0, v0, 0x400
    jal func_00249620
    sh v0, 0x438(s1)
    bnel s0, zero, L00268788
    lwc1 $f0, 0x140(s2)
    lwc1 $f0, 0x140(s2)
    lwc1 $f1, -0x7CF0(gp)
    lwc1 $f20, 0x12CC(s1)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s2)
    lwc1 $f0, 0x148(s2)
    mul.s $f0, $f0, $f1
    b L002687A4
    swc1 $f0, 0x148(s2)
L00268788:
    lwc1 $f1, -0x7CE4(gp)
    lwc1 $f20, 0x12C0(s1)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s2)
    lwc1 $f0, 0x148(s2)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s2)
L002687A4:
    jal func_003EBC20
    addiu a0, s1, 0x2EC0
    jal func_0024C300
    daddu a0, s1, zero
    bnel v0, zero, L002687D4
    addiu a0, s2, 0x1C0
    jal func_002600C0
    addiu a0, s1, 0x860
    c.le.s $f0, $f20
    bc1tl L002687F8
    daddu a0, s1, zero
    addiu a0, s2, 0x1C0
L002687D4:
    jal func_00274A50
    nop
    daddu a2, s1, zero
    daddu a0, s2, zero
    jal func_002676B0
    daddu a1, zero, zero
    sw zero, 0x140(s2)
    b L00268B5C
    sw zero, 0x148(s2)
L002687F8:
    jal func_001EF220
    nop
    daddu a1, v0, zero
    jal func_00274AF0
    addiu a0, s2, 0x1C0
    lw a1, 0x3CC(s1)
    jal func_00274B00
    addiu a0, s2, 0x1C0
    addiu a0, s2, 0x1C0
    daddu a1, s1, zero
    jal func_00274CE0
    addiu a2, zero, 0x3
L00268828:
    lw v0, 0x8(s2)
L0026882C:
    slti at, v0, 0xA
    beql at, zero, L00268B54
    daddu a0, s2, zero
    lw v0, 0x2C(s2)
    bnez v0, L00268854
    nop
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L002688BC
    sw v0, 0x14(s2)
L00268854:
    bnel s0, zero, L002688BC
    sw zero, 0x14(s2)
    jal func_0024E9D0
    daddu a0, s1, zero
    blezl v0, L00268878
    lw v0, 0x14B4(s1)
    addiu v0, zero, 0xA
    b L002688BC
    sw v0, 0x14(s2)
L00268878:
    blezl v0, L002688BC
    sw zero, 0x14(s2)
    lwc1 $f1, 0x14B0(s1)
    lwc1 $f0, -0x7CBC(gp)
    c.lt.s $f1, $f0
    bc1f L002688B8
    nop
    lwc1 $f1, 0x144(s2)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L002688B8
    nop
    addiu v0, zero, 0xA
    b L002688BC
    sw v0, 0x14(s2)
L002688B8:
    sw zero, 0x14(s2)
L002688BC:
    lw v0, 0x14(s2)
    slti at, v0, 0x6
    bnel at, zero, L00268970
    lw v1, 0x430(s1)
    lw v0, 0x430(s1)
    lhu v0, 0x4(v0)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnel v0, zero, L002688F8
    addiu v0, zero, 0x1
    jal func_0024C300
    daddu a0, s1, zero
    beqz v0, L00268AB0
    nop
    addiu v0, zero, 0x1
L002688F8:
    bnel s0, v0, L00268928
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, 0x7
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, 0x1460(s1)
    jal func_0025FE00
    addiu a0, s1, 0x860
    jal func_00249620
    daddu a0, s1, zero
    daddu a0, s1, zero
L00268928:
    jal func_0024A760
    addiu a1, zero, 0x4
    daddu a1, v0, zero
    jal func_0024ADA0
    daddu a0, s1, zero
    addiu v0, zero, 0xA
    daddu a0, s1, zero
    jal func_0024C400
    sw v0, 0x8(s2)
    addiu v1, zero, 0xA5
    bne v0, v1, L00268AB0
    nop
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    b L00268AB0
    nop
L00268970:
    addiu v0, zero, 0x4
    lh v1, 0x0(v1)
    bne v1, v0, L00268AB0
    nop
    lw v0, 0xC(s2)
    slti at, v0, 0x9
    bnez at, L00268AB0
    nop
    lwc1 $f1, 0x12BC(s1)
    lui v0, 0x4270
    mtc1 v0, $f2
    daddu t0, zero, zero
    lwc1 $f0, 0x3DC(s1)
    daddu a3, zero, zero
    mul.s $f1, $f2, $f1
    ori v1, zero, 0x8000
    div.s $f0, $f1, $f0
    nop
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L00268A2C
    slt v0, a3, a2
L002689C8:
    lui at, 0x1
    addu a0, s2, v0
    ori at, at, 0x1
    lw v0, 0xB0(a0)
    slt at, v0, at
    beql at, zero, L00268A28
    addiu a3, a3, 0x1
    lw v0, 0x90(a0)
    lw a1, 0x8C(s2)
    lw a0, 0x12B8(s1)
    subu v0, a1, v0
    andi a1, v0, 0xFFFF
    subu v0, v1, a0
    slt at, v0, a1
    beqz at, L00268A24
    nop
    addiu v0, a0, 0x7FFF
    addiu v0, v0, 0x1
    slt at, a1, v0
    beqz at, L00268A24
    nop
    b L00268A34
    addiu t0, zero, 0x1
L00268A24:
    addiu a3, a3, 0x1
L00268A28:
    slt v0, a3, a2
L00268A2C:
    bnel v0, zero, L002689C8
    sll v0, a3, 2
L00268A34:
    addiu v0, zero, 0x1
    bne t0, v0, L00268AB0
    nop
    beql s0, zero, L00268A70
    daddu a0, s1, zero
    jal func_00249620
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, 0x7
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, 0x1460(s1)
    jal func_0025FE00
    addiu a0, s1, 0x860
    daddu a0, s1, zero
L00268A70:
    jal func_0024A760
    addiu a1, zero, 0x4
    daddu a1, v0, zero
    jal func_0024ADA0
    daddu a0, s1, zero
    addiu v0, zero, 0xA
    daddu a0, s1, zero
    jal func_0024C400
    sw v0, 0x8(s2)
    addiu v1, zero, 0xA5
    bne v0, v1, L00268AB0
    nop
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
L00268AB0:
    bnel s0, zero, L00268AD8
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_00272F40
    daddu a1, s1, zero
    beqz v0, L00268AD4
    nop
    addiu v0, zero, 0x1
    sb v0, 0x4F(s2)
L00268AD4:
    daddu a0, s2, zero
L00268AD8:
    jal func_00272B20
    daddu a1, s1, zero
    beql v0, zero, L00268B04
    daddu a0, s2, zero
    jal func_00274A50
    addiu a0, s2, 0x1C0
    lbu v0, 0x4F(s2)
    bnez v0, L00268B00
    nop
    sb zero, 0x37E(s1)
L00268B00:
    daddu a0, s2, zero
L00268B04:
    jal func_00272930
    daddu a1, s1, zero
    bnel v0, zero, L00268B60
    ld ra, 0x40(sp)
    daddu a0, s2, zero
    jal func_00273890
    daddu a1, s1, zero
    bnez v0, L00268B5C
    nop
    daddu a0, s2, zero
    jal func_00273170
    daddu a1, s1, zero
    bnez v0, L00268B5C
    nop
    daddu a0, s2, zero
    jal func_00273030
    daddu a1, s1, zero
    bnez v0, L00268B5C
    nop
    daddu a0, s2, zero
L00268B54:
    jal func_00273300
    daddu a1, s1, zero
L00268B5C:
    ld ra, 0x40(sp)
L00268B60:
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

