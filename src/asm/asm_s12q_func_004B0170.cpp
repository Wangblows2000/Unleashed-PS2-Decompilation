/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00341F00(void);
extern "C" void func_00345C30(void);
extern "C" void func_00345C70(void);
extern "C" void func_00348BB0(void);
extern "C" void func_00348E40(void);
extern "C" void func_00349310(void);
extern "C" void func_0041FE80(void);
extern "C" void func_00420340(void);
extern "C" void func_00420540(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_004B1320(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004B0170(void) {
    addiu sp, sp, -0x170
    sd ra, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lbu v0, 0x60C(a0)
    beqz v0, L004B01BC
    daddu s0, a0, zero
    lh v0, 0x688(s0)
    xor v0, v0, zero
    b L004B01DC
    sltiu v0, v0, 0x1
L004B01BC:
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    xor v0, v0, zero
    sltiu v0, v0, 0x1
L004B01DC:
    lw a1, 0x284(s0)
    lwc1 $f0, -0x7EF0(gp)
    andi s2, v0, 0xFF
    lui a3, 0x76
    lui v1, 0x76
    lui v0, 0x76
    swc1 $f0, 0xC8(a1)
    lui a2, 0x76
    lwc1 $f0, 0x6F20(a3)
    lui a1, 0x80
    lwc1 $f1, 0x6F28(v1)
    lh t0, 0x678(s0)
    lwc1 $f2, 0x6F24(a2)
    addiu a0, sp, 0x80
    swc1 $f0, 0x90(sp)
    lh a3, 0x66A(s0)
    lwc1 $f0, 0x6F2C(v0)
    lh v1, 0x664(s0)
    swc1 $f2, 0x94(sp)
    addiu a1, a1, 0x2E30
    swc1 $f1, 0x98(sp)
    sll v0, t0, 2
    addu a2, v0, sp
    sll v0, v1, 1
    swc1 $f0, 0x9C(sp)
    addu v0, v0, v1
    sll v0, v0, 2
    lw a2, 0x90(a2)
    addu v0, a3, v0
    jal func_00681230
    addiu a3, v0, 0x1
    lwc1 $f0, -0x5870(gp)
    lh s1, 0x66A(s0)
    lwc1 $f1, -0x5868(gp)
    daddu s3, zero, zero
    lwc1 $f2, -0x586C(gp)
    swc1 $f0, 0x168(sp)
    lwc1 $f0, -0x5864(gp)
    swc1 $f1, 0x160(sp)
    swc1 $f2, 0x16C(sp)
    jal func_00420340
    swc1 $f0, 0x164(sp)
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B02CC
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B02CC:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s1, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    addiu v1, zero, 0x2
    beql v0, v1, L004B0378
    daddiu s3, zero, 0x1
    jal func_00420340
    lh s1, 0x66A(s0)
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B0348
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B0348:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s1, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    addiu v1, zero, 0x3
    bne v0, v1, L004B0378
    nop
    daddiu s3, zero, 0x1
L004B0378:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x148
    daddu a1, s0, zero
    addiu a2, a2, 0x2D40
    mtc1 zero, $f20
    jal func_004B1320
    addiu a3, a3, 0x2E38
    lwc1 $f1, 0x148(sp)
    lui a2, 0x80
    lwc1 $f0, 0x14C(sp)
    lui a3, 0x80
    addiu a0, sp, 0x140
    daddu a1, s0, zero
    swc1 $f1, 0x158(sp)
    addiu a2, a2, 0x2D40
    addiu a3, a3, 0x2E40
    jal func_004B1320
    swc1 $f0, 0x15C(sp)
    lwc1 $f1, 0x140(sp)
    lwc1 $f0, 0x144(sp)
    swc1 $f1, 0x150(sp)
    bnez s2, L004B03E0
    swc1 $f0, 0x154(sp)
    lui v0, 0x4040
    mtc1 v0, $f20
L004B03E0:
    addiu a0, sp, 0x130
    jal func_000DCC90
    addiu a1, sp, 0x80
    andi v0, s3, 0xFF
    addiu a0, sp, 0x120
    sll s3, v0, 2
    addu v0, s3, sp
    lw s4, 0x168(v0)
    jal func_000DCC90
    daddu a1, s4, zero
    lwc1 $f2, 0x15C(sp)
    lw a0, 0x284(s0)
    lwc1 $f0, 0x154(sp)
    addiu a1, sp, 0x130
    lwc1 $f1, 0x150(sp)
    addiu a2, sp, 0x120
    lwc1 $f12, 0x158(sp)
    addiu a3, zero, -0x1
    sub.s $f0, $f0, $f2
    addiu t0, zero, 0x1
    daddu t1, zero, zero
    sub.s $f13, $f2, $f20
    sub.s $f14, $f1, $f12
    jal func_00341F00
    sub.s $f15, $f0, $f20
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal func_000DCC90
    addiu a1, sp, 0x80
    lw a0, 0x284(s0)
    jal func_00345C30
    addiu a1, sp, 0x110
    daddu s1, v0, zero
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x100
    jal func_000DCC90
    addiu a1, sp, 0x80
    daddu a1, s4, zero
    jal func_000DCC90
    addiu a0, sp, 0xF0
    lw a0, 0x284(s0)
    addiu a1, sp, 0x100
    jal func_00345C70
    addiu a2, sp, 0xF0
    daddu s4, v0, zero
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x284(s0)
    lwc1 $f12, 0x628(s0)
    daddu a2, s4, zero
    jal func_00348BB0
    daddu a1, s1, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xE8
    daddu a1, s0, zero
    addiu a2, a2, 0x2D40
    jal func_004B1320
    addiu a3, a3, 0x2E48
    lui a2, 0x80
    lui a3, 0x80
    lwc1 $f23, 0xE8(sp)
    addiu a0, sp, 0xE0
    lwc1 $f24, 0xEC(sp)
    daddu a1, s0, zero
    addiu a2, a2, 0x2D40
    jal func_004B1320
    addiu a3, a3, 0x2E50
    lwc1 $f22, 0xE4(sp)
    bnez s2, L004B0530
    lwc1 $f21, 0xE0(sp)
    lui v0, 0x40A0
    mtc1 v0, $f20
L004B0530:
    addiu a0, sp, 0xD0
    jal func_000DCC90
    addiu a1, sp, 0x80
    addu v0, s3, sp
    addiu a0, sp, 0xC0
    lw s3, 0x160(v0)
    jal func_000DCC90
    daddu a1, s3, zero
    lw a0, 0x284(s0)
    addiu a1, sp, 0xD0
    jal func_00345C70
    addiu a2, sp, 0xC0
    daddu s2, v0, zero
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_000DCC90
    addiu a1, sp, 0x80
    daddu a1, s3, zero
    jal func_000DCC90
    addiu a0, sp, 0xA0
    sub.s $f0, $f22, $f24
    lw a0, 0x284(s0)
    addiu a1, sp, 0xB0
    addiu a2, sp, 0xA0
    addiu a3, zero, -0x1
    addiu t0, zero, 0x1
    daddu t1, zero, zero
    sub.s $f14, $f21, $f23
    sub.s $f13, $f24, $f20
    sub.s $f15, $f0, $f20
    jal func_00341F00
    mov.s $f12, $f23
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x284(s0)
    lwc1 $f12, 0x62C(s0)
    daddu a1, s1, zero
    jal func_00348E40
    daddu a2, s2, zero
    lw a0, 0x284(s0)
    lwc1 $f12, 0x630(s0)
    daddu a1, s1, zero
    jal func_00348BB0
    daddu a2, s2, zero
    jal func_00349310
    lw a0, 0x284(s0)
    ld ra, 0x70(sp)
    lwc1 $f24, 0x10(sp)
    lq s4, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

