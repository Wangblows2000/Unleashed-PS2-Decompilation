/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6C10(void);
extern "C" void func_00102DC0(void);
extern "C" void NeParticle_CEffectPlayData_Construct(void);
extern "C" void func_00104E30(void);
extern "C" void func_001053F0(void);
extern "C" void func_005187D0(void);
extern "C" void func_00518850(void);
extern "C" void func_00520C30(void);
extern "C" void func_0067B090(void);
#pragma schedule off
extern "C" asm void func_001054A0(void) {
    addiu sp, sp, -0xD0
    lui v0, 0x3F80
    mtc1 a3, $f0
    sd ra, 0x90(sp)
    cvt.s.w $f1, $f0
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    mtc1 v0, $f0
    sq s2, 0x20(sp)
    div.s $f0, $f0, $f1
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s3, zero, zero
    sw a3, -0x754C(gp)
    sw a1, 0xC0(sp)
    swc1 $f1, -0x7548(gp)
    swc1 $f0, -0x7544(gp)
    lw s2, 0x14(a0)
    b L00105B70
    sw a2, 0xB0(sp)
L00105504:
    beqz v0, L00105AB8
    lw s6, 0x13C(s2)
    lwc1 $f2, 0x30(s2)
    lwc1 $f1, 0x20(s2)
    mtc1 zero, $f0
    nop
    add.s $f1, $f1, $f2
    swc1 $f1, 0x20(s2)
    lwc1 $f2, 0x34(s2)
    lwc1 $f1, 0x24(s2)
    add.s $f1, $f1, $f2
    swc1 $f1, 0x24(s2)
    lwc1 $f2, 0x38(s2)
    lwc1 $f1, 0x28(s2)
    add.s $f1, $f1, $f2
    swc1 $f1, 0x28(s2)
    lwc1 $f2, 0x40(s2)
    lwc1 $f1, 0x30(s2)
    add.s $f1, $f1, $f2
    swc1 $f1, 0x30(s2)
    lwc1 $f2, 0x44(s2)
    lwc1 $f1, 0x34(s2)
    add.s $f1, $f1, $f2
    swc1 $f1, 0x34(s2)
    lwc1 $f2, 0x48(s2)
    lwc1 $f1, 0x38(s2)
    add.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00105598
    swc1 $f1, 0x38(s2)
    swc1 $f0, 0x38(s2)
    lwc1 $f0, 0x50(s2)
    swc1 $f0, 0x40(s2)
    lwc1 $f0, 0x54(s2)
    swc1 $f0, 0x44(s2)
    lwc1 $f0, 0x58(s2)
    swc1 $f0, 0x48(s2)
L00105598:
    b L001057A4
    daddu a2, zero, zero
L001055A0:
    sll v1, a2, 2
    lw v0, 0x70(s2)
    lw a3, 0xC(s2)
    addu t0, a0, v1
    lw a1, 0x0(t0)
    addu v0, v0, v1
    lw v0, 0x0(v0)
    sll a0, a1, 6
    addu v0, v0, a0
    lw v0, 0x0(v0)
    slt v0, a3, v0
    bnel v0, zero, L0010566C
    daddu a1, zero, zero
    addiu v0, a1, 0x1
    sll a0, a2, 4
    daddu a1, zero, zero
    sw v0, 0x0(t0)
L001055E4:
    lw t2, 0x70(s2)
    sll v0, a1, 2
    lw t1, 0x6C(s2)
    addiu a1, a1, 0x1
    lw t0, 0x64(s2)
    sltiu a3, a1, 0x4
    addu t3, v1, t2
    addu t2, v1, t1
    lw t2, 0x0(t2)
    addu t0, a0, t0
    lw t1, 0x0(t3)
    addu t0, t0, v0
    sll t2, t2, 6
    addu t1, t1, t2
    addu t1, t1, v0
    lwc1 $f0, 0x10(t1)
    swc1 $f0, 0x0(t0)
    lw t2, 0x70(s2)
    lw t1, 0x6C(s2)
    lw t0, 0x68(s2)
    addu t3, v1, t2
    addu t2, v1, t1
    lw t2, 0x0(t2)
    addu t0, a0, t0
    lw t1, 0x0(t3)
    addu t0, t0, v0
    sll t2, t2, 6
    addu t1, t1, t2
    addu v0, t1, v0
    lwc1 $f0, 0x20(v0)
    bnez a3, L001055E4
    swc1 $f0, 0x0(t0)
    b L001056EC
    lw a1, 0x7C(s2)
L0010566C:
    sll a0, a2, 4
L00105670:
    lw t1, 0x68(s2)
    sll v0, a1, 2
    lw t0, 0x64(s2)
    addiu a1, a1, 0x1
    sltiu a3, a1, 0x4
    addu t1, a0, t1
    addu t0, a0, t0
    addu t1, t1, v0
    addu t0, t0, v0
    lwc1 $f1, 0x0(t1)
    lwc1 $f0, 0x0(t0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x0(t0)
    lw t2, 0x70(s2)
    lw t1, 0x6C(s2)
    lw t0, 0x68(s2)
    addu t3, v1, t2
    addu t2, v1, t1
    lw t2, 0x0(t2)
    addu t0, a0, t0
    lw t1, 0x0(t3)
    addu t0, t0, v0
    lwc1 $f0, 0x0(t0)
    sll t2, t2, 6
    addu t1, t1, t2
    addu v0, t1, v0
    lwc1 $f1, 0x30(v0)
    add.s $f0, $f0, $f1
    bnez a3, L00105670
    swc1 $f0, 0x0(t0)
    lw a1, 0x7C(s2)
L001056EC:
    lw v0, 0x80(s2)
    lw t0, 0xC(s2)
    addu t1, a1, v1
    lw a3, 0x0(t1)
    addu v0, v0, v1
    lw v0, 0x0(v0)
    sll a1, a3, 6
    addu v0, v0, a1
    lw v0, 0x0(v0)
    slt v0, t0, v0
    bnel v0, zero, L00105728
    daddu a1, zero, zero
    addiu v0, a3, 0x1
    sw v0, 0x0(t1)
    daddu a1, zero, zero
L00105728:
    lw t1, 0x78(s2)
    sll v0, a1, 2
    lw t0, 0x74(s2)
    addiu a1, a1, 0x1
    sltiu a3, a1, 0x3
    addu t1, a0, t1
    addu t0, a0, t0
    addu t1, t1, v0
    addu t0, t0, v0
    lwc1 $f1, 0x0(t1)
    lwc1 $f0, 0x0(t0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x0(t0)
    lw t2, 0x80(s2)
    lw t1, 0x7C(s2)
    lw t0, 0x78(s2)
    addu t3, v1, t2
    addu t2, v1, t1
    lw t2, 0x0(t2)
    addu t0, a0, t0
    lw t1, 0x0(t3)
    addu t0, t0, v0
    lwc1 $f0, 0x0(t0)
    sll t2, t2, 6
    addu t1, t1, t2
    addu v0, t1, v0
    lwc1 $f1, 0x30(v0)
    add.s $f0, $f0, $f1
    bnez a3, L00105728
    swc1 $f0, 0x0(t0)
    addiu a2, a2, 0x1
L001057A4:
    lw v0, 0x11C(s2)
    slt v0, a2, v0
    bnel v0, zero, L001055A0
    lw a0, 0x6C(s2)
    lw v1, 0x4(s2)
    addiu v0, zero, 0x2
    beql v1, v0, L00105870
    daddu s1, zero, zero
    b L00105888
    lw a0, 0x124(s2)
L001057CC:
    sll v1, s1, 6
    addu s0, v0, v1
    jal func_00520C30
    daddu a0, s0, zero
    lw v0, 0x74(s2)
    sll s5, s1, 4
    daddu a0, s0, zero
    addu v0, v0, s5
    lwc1 $f2, 0x0(v0)
    lwc1 $f1, 0x4(v0)
    lwc1 $f0, 0x8(v0)
    cvt.w.s $f2, $f2
    cvt.w.s $f1, $f1
    cvt.w.s $f0, $f0
    mfc1 a2, $f2
    mfc1 a3, $f1
    mfc1 t0, $f0
    jal func_005187D0
    daddu a1, s0, zero
    lw v1, 0x60(s2)
    andi v0, v1, 0x1
    beql v0, zero, L00105838
    lw v0, 0x64(s2)
    lw v0, 0x64(s2)
    addu a0, v0, s5
    b L00105840
    lwc1 $f12, 0x0(a0)
L00105838:
    addu a0, v0, s5
    lwc1 $f12, 0x4(a0)
L00105840:
    andi v0, v1, 0x2
    beql v0, zero, L00105850
    lwc1 $f13, 0x8(a0)
    lwc1 $f13, 0x0(a0)
L00105850:
    andi v0, v1, 0x4
    beql v0, zero, L00105860
    lwc1 $f14, 0xC(a0)
    lwc1 $f14, 0x0(a0)
L00105860:
    daddu a0, s0, zero
    jal func_00518850
    daddu a1, s0, zero
    addiu s1, s1, 0x1
L00105870:
    lw v0, 0x11C(s2)
    slt v0, s1, v0
    bnel v0, zero, L001057CC
    lw v0, 0x124(s2)
    b L001058AC
    lw a0, 0xB0(s2)
L00105888:
    lui v0, 0x3F80
    mtc1 v0, $f1
    lwc1 $f0, 0x0(a0)
    c.eq.s $f1, $f0
    bc1t L001058A8
    nop
    jal func_00520C30
    nop
L001058A8:
    lw a0, 0xB0(s2)
L001058AC:
    lw v0, 0xB4(s2)
    lw a1, 0xC(s2)
    sll v1, a0, 6
    addu v0, v0, v1
    lw v0, 0x0(v0)
    slt v0, a1, v0
    bnel v0, zero, L0010592C
    daddu a3, zero, zero
    addiu v0, a0, 0x1
    daddu a3, zero, zero
    sw v0, 0xB0(s2)
L001058D8:
    lw v0, 0xB0(s2)
    sll a2, a3, 2
    lw v1, 0xB4(s2)
    addu a1, s2, a2
    addiu a3, a3, 0x1
    sll a0, v0, 6
    addu v1, v1, a0
    sltiu v0, a3, 0x4
    addu v1, v1, a2
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x90(a1)
    lw a0, 0xB0(s2)
    lw v1, 0xB4(s2)
    sll a0, a0, 6
    addu v1, v1, a0
    addu v1, v1, a2
    lwc1 $f0, 0x20(v1)
    bnez v0, L001058D8
    swc1 $f0, 0xA0(a1)
    b L00105978
    lw v0, 0x114(s2)
L0010592C:
    sll a2, a3, 2
    addu a1, s2, a2
    addiu a3, a3, 0x1
    lwc1 $f1, 0x90(a1)
    sltiu v0, a3, 0x4
    lwc1 $f0, 0xA0(a1)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x90(a1)
    lw a0, 0xB0(s2)
    lwc1 $f0, 0xA0(a1)
    lw v1, 0xB4(s2)
    sll a0, a0, 6
    addu v1, v1, a0
    addu v1, v1, a2
    lwc1 $f1, 0x30(v1)
    add.s $f0, $f0, $f1
    bnez v0, L0010592C
    swc1 $f0, 0xA0(a1)
    lw v0, 0x114(s2)
L00105978:
    beql v0, zero, L001059EC
    lw a0, 0x118(s2)
    lwc1 $f1, 0xD0(s2)
    lwc1 $f0, 0x100(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x100(s2)
    lwc1 $f1, 0xD4(s2)
    lwc1 $f0, 0x104(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x104(s2)
    lwc1 $f1, 0xD8(s2)
    lwc1 $f0, 0x108(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x108(s2)
    lwc1 $f1, 0x100(s2)
    lwc1 $f0, 0xE0(s2)
    jal func_0067B090
    mul.s $f12, $f1, $f0
    lwc1 $f1, 0xF0(s2)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC0(s2)
    lwc1 $f1, 0x104(s2)
    lwc1 $f0, 0xE4(s2)
    jal func_0067B090
    mul.s $f12, $f1, $f0
    lwc1 $f1, 0xF4(s2)
    mul.s $f0, $f1, $f0
    b L00105AB8
    swc1 $f0, 0xC4(s2)
L001059EC:
    lw v0, 0x110(s2)
    lw a1, 0xC(s2)
    sll v1, a0, 6
    addu v0, v0, v1
    lw v0, 0x0(v0)
    slt v0, a1, v0
    bnel v0, zero, L00105A4C
    lwc1 $f1, 0xD0(s2)
    addiu v0, a0, 0x1
    daddu a3, zero, zero
    sw v0, 0x118(s2)
L00105A18:
    lw v0, 0x118(s2)
    sll a2, a3, 2
    lw a0, 0x110(s2)
    addiu a3, a3, 0x1
    addu v1, s2, a2
    sll a1, v0, 6
    addu a0, a0, a1
    sltiu v0, a3, 0x2
    addu a0, a0, a2
    lwc1 $f0, 0x20(a0)
    bnez v0, L00105A18
    swc1 $f0, 0xD0(v1)
    lwc1 $f1, 0xD0(s2)
L00105A4C:
    lwc1 $f0, 0xC0(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xC0(s2)
    lwc1 $f1, 0xD4(s2)
    lwc1 $f0, 0xC4(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xC4(s2)
    lwc1 $f1, 0xD8(s2)
    lwc1 $f0, 0xC8(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xC8(s2)
    lw v1, 0x118(s2)
    lwc1 $f1, 0xD0(s2)
    lw v0, 0x110(s2)
    sll v1, v1, 6
    addu v0, v0, v1
    lwc1 $f0, 0x30(v0)
    add.s $f0, $f1, $f0
    swc1 $f0, 0xD0(s2)
    lwc1 $f1, 0x34(v0)
    lwc1 $f0, 0xD4(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xD4(s2)
    lwc1 $f1, 0x38(v0)
    lwc1 $f0, 0xD8(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xD8(s2)
L00105AB8:
    lw v0, 0xC(s2)
    addiu v1, v0, 0x1
    sw v1, 0xC(s2)
    lw v0, 0x10(s2)
    slt v0, v1, v0
    bnel v0, zero, L00105B6C
    daddu s2, s6, zero
    lw v1, 0x18(s4)
    beql v1, zero, L00105B20
    lw v1, 0x13C(s2)
    lw a1, 0x144(s2)
    sll v0, a1, 2
    addu a0, v1, v0
    lw v0, 0x0(a0)
    bne s2, v0, L00105B1C
    nop
    lw v1, 0x140(s2)
    beql v1, zero, L00105B1C
    sw zero, 0x0(a0)
    lw v0, 0x144(v1)
    bne v0, a1, L00105B18
    nop
    b L00105B1C
    sw v1, 0x0(a0)
L00105B18:
    sw zero, 0x0(a0)
L00105B1C:
    lw v1, 0x13C(s2)
L00105B20:
    beql v1, zero, L00105B34
    lw v1, 0x140(s2)
    lw v0, 0x140(s2)
    sw v0, 0x140(v1)
    lw v1, 0x140(s2)
L00105B34:
    beql v1, zero, L00105B48
    lw v0, 0x13C(s2)
    lw v0, 0x13C(s2)
    b L00105B4C
    sw v0, 0x13C(v1)
L00105B48:
    sw v0, 0x14(s4)
L00105B4C:
    beqz s2, L00105B68
    nop
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00105B68:
    daddu s2, s6, zero
L00105B6C:
    addiu s3, s3, 0x1
L00105B70:
    bnel s2, zero, L00105504
    lw v0, 0x10(s2)
    lw v0, 0x1C(s4)
    daddu fp, zero, zero
    andi v0, v0, 0x8
    bnez v0, L00105E24
    sw zero, 0xA0(sp)
    b L00105E14
    daddu s2, zero, zero
L00105B94:
    beql a3, zero, L00105E28
    lw v0, 0x4(s4)
    sll v1, s2, 1
    lw v0, 0x4(s4)
    addu v1, v1, s2
    sll v1, v1, 5
    subu v1, v1, s2
    sll s5, v1, 5
    addu v1, a3, s5
    lw a2, 0x10(v1)
    slt at, v0, a2
    beql at, zero, L00105BD4
    lw a1, 0xC(v1)
    addiu a0, zero, 0x1
    sw a0, 0xA0(sp)
    lw a1, 0xC(v1)
L00105BD4:
    slt a0, v0, a1
    bnel a0, zero, L00105BF0
    lw a0, 0x8(s4)
    slt a0, v0, a2
    bnel a0, zero, L00105BFC
    addu t0, a3, s5
    lw a0, 0x8(s4)
L00105BF0:
    bgezl a0, L00105E14
    addiu s2, s2, 0x1
    addu t0, a3, s5
L00105BFC:
    lw a3, 0x18(t0)
    lwc1 $f6, 0x264(t0)
    blez a3, L00105C98
    addiu fp, zero, 0x1
    subu a0, v0, a1
    lw a1, 0x14(t0)
    div a0, a1
    mfhi t2
    b L00105C8C
    daddu t1, zero, zero
L00105C24:
    addu a2, t0, a0
    lw a0, 0x1C(a2)
    slt at, t2, a0
    beql at, zero, L00105C88
    subu t2, t2, a0
    mtc1 t2, $f0
    addiu a0, t2, 0x1
    cvt.s.w $f3, $f0
    mult a1, t2, a0
    lui a0, 0x3F00
    mtc1 a1, $f0
    nop
    cvt.s.w $f5, $f0
    lwc1 $f0, 0x28(a2)
    lwc1 $f1, 0x20(a2)
    lwc1 $f2, 0x24(a2)
    mul.s $f5, $f0, $f5
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    mtc1 a0, $f4
    madda.s $f3, $f2
    madd.s $f0, $f4, $f5
    b L00105C98
    mul.s $f6, $f6, $f0
L00105C88:
    addiu t1, t1, 0x1
L00105C8C:
    slt a0, t1, a3
    bnel a0, zero, L00105C24
    sll a0, t1, 4
L00105C98:
    cvt.w.s $f0, $f6
    lw a1, -0x754C(gp)
    mfc1 a0, $f0
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f0, $f6, $f0
    nop
    cvt.w.s $f0, $f0
    mfc1 s1, $f0
    nop
    bnez s1, L00105CF0
    nop
    blez a0, L00105CF0
    nop
    div a1, a0
    mflo a0
    div v0, a0
    mfhi v0
    bnez v0, L00105CF0
    nop
    addiu s1, s1, 0x1
L00105CF0:
    bnel s1, zero, L00105D10
    lw a0, 0x0(v1)
    lw v0, 0x1C(s4)
    andi v0, v0, 0x80
    bnez v0, L00105D0C
    nop
    addiu s1, zero, 0x1
L00105D0C:
    lw a0, 0x0(v1)
L00105D10:
    lw a1, 0x14(s4)
    b L00105D2C
    daddu a2, zero, zero
L00105D1C:
    bnel v0, a0, L00105D2C
    lw a1, 0x13C(a1)
    addiu a2, a2, 0x1
    lw a1, 0x13C(a1)
L00105D2C:
    bnel a1, zero, L00105D1C
    lw v0, 0x130(a1)
    lw v0, 0x274(v1)
    subu s6, v0, a2
    blez s6, L00105E10
    nop
    b L00105E04
    daddu s7, zero, zero
L00105D4C:
    jal func_000D6BD0
    addiu a0, zero, 0x150
    daddu s0, v0, zero
    beqz s0, L00105D6C
    nop
    jal NeParticle_CEffectPlayData_Construct
    daddu a0, s0, zero
    daddu s0, v0, zero
L00105D6C:
    beql s0, zero, L00105E04
    addiu s7, s7, 0x1
    lw v0, 0x10(s4)
    daddu a0, s0, zero
    jal func_00104E30
    addu a1, v0, s5
    lw v0, 0x148(s0)
    bnel v0, zero, L00105DB4
    lw v0, 0x1C(s4)
    beqz s0, L00105E00
    nop
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
    b L00105E00
    nop
L00105DB4:
    daddu a0, s0, zero
    lw a2, 0xC0(sp)
    lw a3, 0xB0(sp)
    ori v0, v0, 0x80
    sw v0, 0x1C(s4)
    lw v0, 0x10(s4)
    addu v0, s5, v0
    lw v0, 0x0(v0)
    sw v0, 0x130(s0)
    lw v0, 0x10(s4)
    jal func_00102DC0
    addu a1, v0, s5
    daddu a1, s0, zero
    daddu a0, s4, zero
    jal func_001053F0
    sw s2, 0x144(s0)
    addiu s6, s6, -0x1
    blez s6, L00105E10
    addiu s3, s3, 0x1
L00105E00:
    addiu s7, s7, 0x1
L00105E04:
    slt v0, s7, s1
    bnez v0, L00105D4C
    nop
L00105E10:
    addiu s2, s2, 0x1
L00105E14:
    lw v0, 0xC(s4)
    slt v0, s2, v0
    bnel v0, zero, L00105B94
    lw a3, 0x10(s4)
L00105E24:
    lw v0, 0x4(s4)
L00105E28:
    addiu v0, v0, 0x1
    sw v0, 0x4(s4)
    lw v1, 0x8(s4)
    bltzl v1, L00105E84
    lw v0, 0xA0(sp)
    lw v0, 0x4(s4)
    slt v0, v0, v1
    bnez v0, L00105E80
    nop
    lw a0, 0x10(s4)
    beql a0, zero, L00105E64
    lw a0, 0x18(s4)
    jal func_000D6C10
    nop
    lw a0, 0x18(s4)
L00105E64:
    beql a0, zero, L00105E78
    sw zero, 0x10(s4)
    jal func_000D6C10
    nop
    sw zero, 0x10(s4)
L00105E78:
    sw zero, 0x18(s4)
    sw zero, 0xC(s4)
L00105E80:
    lw v0, 0xA0(sp)
L00105E84:
    bnel v0, zero, L00105EA0
    addiu v0, zero, 0x1
    bnez fp, L00105E9C
    nop
    blezl s3, L00105EA0
    daddu v0, zero, zero
L00105E9C:
    addiu v0, zero, 0x1
L00105EA0:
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
    addiu sp, sp, 0xD0
}
#pragma schedule on

