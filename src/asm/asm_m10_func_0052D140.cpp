/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00529DB0(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_005371F0(void);
extern "C" void func_00537240(void);
extern "C" void func_00537260(void);
#pragma schedule off
extern "C" asm void func_0052D140(void) {
    addiu sp, sp, -0x170
    daddu t2, zero, zero
    sd ra, 0x90(sp)
    daddu t1, zero, zero
    sq fp, 0x80(sp)
    daddu t0, zero, zero
    sq s7, 0x70(sp)
    daddu a3, zero, zero
    sq s6, 0x60(sp)
    daddu s7, zero, zero
    sq s5, 0x50(sp)
    daddu s6, zero, zero
    sq s4, 0x40(sp)
    daddu s5, a1, zero
    sq s3, 0x30(sp)
    daddu s4, zero, zero
    sq s2, 0x20(sp)
    daddu a2, zero, zero
    sq s1, 0x10(sp)
    daddu t4, zero, zero
    sq s0, 0x0(sp)
    addiu fp, zero, 0x60
    lw v1, 0xC(a1)
    daddiu t7, zero, 0x10
    lw t3, 0x10(a1)
    daddiu t6, zero, 0x8
    sw zero, 0x140(sp)
    daddiu t9, zero, 0x18
    sw v1, 0x150(sp)
    lw v1, 0x4(a1)
    sw zero, 0x130(sp)
    sb zero, 0x12F(sp)
    sq v1, 0xF0(sp)
    addiu a1, zero, 0x1
    b L0052D4D8
    addiu v1, zero, 0x3
L0052D1D0:
    sllv t8, a1, a2
    and t8, t5, t8
    sltu t8, zero, t8
    xori t8, t8, 0x1
    beqz t8, L0052D208
    nop
L0052D1E8:
    addiu a2, a2, 0x1
    sllv t8, a1, a2
    and t8, t5, t8
    sltu t8, zero, t8
    xori t8, t8, 0x1
    bnez t8, L0052D1E8
    nop
    nop
L0052D208:
    beq a2, v1, L0052D460
    nop
    addiu t5, zero, 0x2
    beq a2, t5, L0052D3D8
    nop
    beq a2, a1, L0052D348
    nop
    beqz a2, L0052D238
    nop
    b L0052D4C8
    nop
    nop
L0052D238:
    lw t5, 0x0(a0)
    addiu t8, zero, 0x1003
    beq t5, t8, L0052D320
    nop
    addiu t8, zero, 0x403
    beq t5, t8, L0052D2F8
    nop
    beq t5, v1, L0052D2D0
    nop
    addiu t8, zero, 0x1001
    beq t5, t8, L0052D2B8
    nop
    addiu t8, zero, 0x401
    beq t5, t8, L0052D2A0
    nop
    beq t5, a1, L0052D288
    nop
    b L0052D4C8
    nop
    nop
L0052D288:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0xC
    sw t3, 0x110(sp)
    b L0052D4C8
    sw t5, 0x140(sp)
    nop
L0052D2A0:
    lw t5, 0xC(a0)
    daddu t2, t9, zero
    sw t3, 0x110(sp)
    b L0052D4C8
    sw t5, 0x140(sp)
    nop
L0052D2B8:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x2C
    sw t3, 0x110(sp)
    b L0052D4C8
    sw t5, 0x140(sp)
    nop
L0052D2D0:
    lw t5, 0xC(a0)
    daddu t2, t9, zero
    daddu t1, t9, zero
    sw t3, 0x110(sp)
    daddu s3, t3, zero
    sw t5, 0x140(sp)
    addiu t5, t5, 0xC
    b L0052D4C8
    sw t5, 0x130(sp)
    nop
L0052D2F8:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x24
    sw t3, 0x110(sp)
    daddu t1, t2, zero
    daddu s3, t3, zero
    sw t5, 0x140(sp)
    addiu t5, t5, 0xC
    b L0052D4C8
    sw t5, 0x130(sp)
    nop
L0052D320:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x38
    sw t3, 0x110(sp)
    daddu t1, t2, zero
    daddu s3, t3, zero
    sw t5, 0x140(sp)
    addiu t5, t5, 0xC
    b L0052D4C8
    sw t5, 0x130(sp)
    nop
L0052D348:
    lw t5, 0x10(a0)
    beq t5, fp, L0052D3B8
    nop
    addiu t8, zero, 0x20
    beq t5, t8, L0052D3A8
    nop
    addiu t8, zero, 0x8
    beq t5, t8, L0052D398
    nop
    addiu t8, zero, 0x2
    beq t5, t8, L0052D380
    nop
    b L0052D4C8
    nop
L0052D380:
    lw t5, 0x1C(a0)
    daddiu t1, zero, 0xC
    daddu s3, t3, zero
    b L0052D4C8
    sw t5, 0x130(sp)
    nop
L0052D398:
    lw s7, 0x1C(a0)
    sb t7, 0x12F(sp)
    b L0052D4C8
    daddu s2, t3, zero
L0052D3A8:
    lw s4, 0x1C(a0)
    daddu t0, t6, zero
    b L0052D4C8
    daddu s1, t3, zero
L0052D3B8:
    lw s4, 0x1C(a0)
    daddu t0, t7, zero
    daddu a3, t7, zero
    daddu s1, t3, zero
    daddu s0, t3, zero
    b L0052D4C8
    addiu s6, s4, 0x8
    nop
L0052D3D8:
    lw t5, 0x20(a0)
    beq t5, fp, L0052D440
    nop
    addiu t8, zero, 0x40
    beq t5, t8, L0052D430
    nop
    addiu t8, zero, 0x20
    beq t5, t8, L0052D420
    nop
    addiu t8, zero, 0x8
    beq t5, t8, L0052D410
    nop
    b L0052D4C8
    nop
L0052D410:
    lw s7, 0x2C(a0)
    sb t7, 0x12F(sp)
    b L0052D4C8
    daddu s2, t3, zero
L0052D420:
    lw s4, 0x2C(a0)
    daddu t0, t6, zero
    b L0052D4C8
    daddu s1, t3, zero
L0052D430:
    lw s6, 0x2C(a0)
    daddu a3, t6, zero
    b L0052D4C8
    daddu s0, t3, zero
L0052D440:
    lw s4, 0x2C(a0)
    daddu t0, t7, zero
    daddu a3, t7, zero
    daddu s1, t3, zero
    daddu s0, t3, zero
    b L0052D4C8
    addiu s6, s4, 0x8
    nop
L0052D460:
    lw t5, 0x30(a0)
    beq t5, fp, L0052D4B0
    nop
    addiu t8, zero, 0x40
    beq t5, t8, L0052D4A0
    nop
    addiu t8, zero, 0x20
    beq t5, t8, L0052D490
    nop
    b L0052D4C8
    nop
    nop
L0052D490:
    lw s4, 0x3C(a0)
    daddu t0, t6, zero
    b L0052D4C8
    daddu s1, t3, zero
L0052D4A0:
    lw s6, 0x3C(a0)
    daddu s0, t3, zero
    b L0052D4C8
    daddu a3, t6, zero
L0052D4B0:
    lw s4, 0x3C(a0)
    daddu t0, t7, zero
    daddu a3, t7, zero
    daddu s1, t3, zero
    daddu s0, t3, zero
    addiu s6, s4, 0x8
L0052D4C8:
    addiu a2, a2, 0x1
    addiu t3, t3, 0x2
    addiu t4, t4, 0x1
    nop
L0052D4D8:
    lq t5, 0xF0(sp)
    slt t5, t4, t5
    bnel t5, zero, L0052D1D0
    lw t5, 0x0(s5)
    lw v1, 0x8(s5)
    blez v1, L0052D888
    sw zero, 0x160(sp)
    andi v0, t2, 0xFF
    sq v0, 0xE0(sp)
    andi v0, t1, 0xFF
    sq v0, 0xD0(sp)
    lbu v0, 0x12F(sp)
    daddu v0, v0, zero
    sq v0, 0xC0(sp)
    andi v0, t0, 0xFF
    sq v0, 0xB0(sp)
    andi v0, a3, 0xFF
    sq v0, 0xA0(sp)
    lw v0, 0x150(sp)
L0052D524:
    lhu v0, 0x0(v0)
    sw v0, 0x100(sp)
    lui v0, 0x8A
    lw v1, -0x377C(v0)
    addiu v0, zero, 0x2710
    mult v1, v1, v0
    lw v0, 0x160(sp)
    jal func_00529DB0
    addu a0, v0, v1
L0052D548:
    lw v0, 0x100(sp)
    slti at, v0, 0x1B
    bnez at, L0052D568
    nop
    addiu v0, v0, -0x18
    addiu fp, zero, 0x1A
    b L0052D570
    sw v0, 0x100(sp)
L0052D568:
    daddu fp, v0, zero
    sw zero, 0x100(sp)
L0052D570:
    jal func_005371F0
    nop
    jal func_005371A0
    addiu a0, zero, 0x1
    daddu a0, v0, zero
    daddu a1, fp, zero
    addiu a2, zero, 0x3
    jal func_00537240
    addiu a3, zero, 0x4
    blez fp, L0052D810
    daddu a1, zero, zero
    lui a0, 0x4F00
    lui v1, 0x437F
    mtc1 a0, $f2
    lui a0, 0x4300
    mtc1 v1, $f3
    mtc1 a0, $f1
    lui v1, 0x8000
    lui a0, 0x3F80
    nop
L0052D5C0:
    lw a2, 0x110(sp)
    lw a3, 0x4(s5)
    lhu t0, 0x0(a2)
    sll a3, a3, 1
    lq a2, 0xE0(sp)
    mult t0, t0, a2
    lw a2, 0x110(sp)
    addu a2, a2, a3
    sw a2, 0x110(sp)
    lw a2, 0x140(sp)
    addu a2, a2, t0
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(a2)
    lw a2, 0x130(sp)
    swc1 $f0, 0x8(v0)
    beqz a2, L0052D650
    sw a0, 0xC(v0)
    lhu t0, 0x0(s3)
    lq a2, 0xD0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    sll a2, a3, 1
    addu s3, s3, a2
    lw a2, 0x130(sp)
    addu a3, a2, t0
    lw a2, 0x0(a3)
    sw a2, 0x10(v0)
    lw a2, 0x4(a3)
    sw a2, 0x14(v0)
    lw a2, 0x8(a3)
    sw a2, 0x18(v0)
    sw a0, 0x1C(v0)
    nop
L0052D650:
    beqz s7, L0052D788
    nop
    lhu t0, 0x0(s2)
    lq a2, 0xC0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    addu t0, s7, t0
    sll a2, a3, 1
    lwc1 $f0, 0x0(t0)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1t L0052D694
    addu s2, s2, a2
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    b L0052D6AC
    lwc1 $f0, 0x4(t0)
L0052D694:
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, v1
    lwc1 $f0, 0x4(t0)
L0052D6AC:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052D6CC
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L0052D6E0
    lwc1 $f0, 0x8(t0)
L0052D6CC:
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v1
    lwc1 $f0, 0x8(t0)
L0052D6E0:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052D700
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    b L0052D714
    lwc1 $f0, 0xC(t0)
L0052D700:
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    nop
    or t2, t2, v1
    lwc1 $f0, 0xC(t0)
L0052D714:
    mul.s $f0, $f1, $f0
    c.le.s $f2, $f0
    bc1tl L0052D734
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t1, $f0
    b L0052D744
    nop
L0052D734:
    cvt.w.s $f0, $f0
    mfc1 t1, $f0
    nop
    or t1, t1, v1
L0052D744:
    beqz s4, L0052D778
    nop
    addiu a3, a3, 0x1
    addiu a2, a2, 0x1
    srl t0, a3, 1
    srl a3, a2, 1
    sw t0, 0x10(v0)
    addiu a2, t2, 0x1
    sw a3, 0x14(v0)
    srl a2, a2, 1
    sw a2, 0x18(v0)
    b L0052D788
    sw t1, 0x1C(v0)
L0052D778:
    sw a3, 0x10(v0)
    sw a2, 0x14(v0)
    sw t2, 0x18(v0)
    sw t1, 0x1C(v0)
L0052D788:
    beqz s4, L0052D7C0
    nop
    lhu t0, 0x0(s1)
    lq a2, 0xB0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    sll a2, a3, 1
    addu s1, s1, a2
    addu a2, s4, t0
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x20(v0)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0x24(v0)
    nop
L0052D7C0:
    beqz s6, L0052D7F8
    nop
    lhu t0, 0x0(s0)
    lq a2, 0xA0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    sll a2, a3, 1
    addu s0, s0, a2
    addu a2, s6, t0
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x28(v0)
    lwc1 $f0, 0x4(a2)
    b L0052D800
    swc1 $f0, 0x2C(v0)
L0052D7F8:
    sw a0, 0x28(v0)
    sw zero, 0x2C(v0)
L0052D800:
    addiu a1, a1, 0x1
    slt a2, a1, fp
    bnez a2, L0052D5C0
    addiu v0, v0, 0x30
L0052D810:
    jal func_00537260
    daddu a0, v0, zero
    jal func_005371B0
    daddu a0, v0, zero
    lw v1, 0x100(sp)
    blez v1, L0052D850
    nop
    lw v1, 0x4(s5)
    sll a0, v1, 2
    lw v1, 0x110(sp)
    subu s3, s3, a0
    subu s2, s2, a0
    subu s1, s1, a0
    subu s0, s0, a0
    subu v1, v1, a0
    sw v1, 0x110(sp)
L0052D850:
    lw v1, 0x100(sp)
    bgtz v1, L0052D548
    nop
    lw v1, 0x150(sp)
    lw a0, 0x8(s5)
    addiu v1, v1, 0x2
    sw v1, 0x150(sp)
    lw v1, 0x160(sp)
    addiu v1, v1, 0x1
    sw v1, 0x160(sp)
    slt v1, v1, a0
    bnel v1, zero, L0052D524
    lw v0, 0x150(sp)
    nop
L0052D888:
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
    addiu sp, sp, 0x170
}
#pragma schedule on

