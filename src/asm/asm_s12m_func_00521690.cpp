/* ASM FALLBACK: 1 C attempt did not reproduce the original (instruction scheduling of interleaved global float and bitfield stores) */
#include "common.h"
extern "C" void NnLibrary_Initialize(void);
extern "C" void func_00527C80(void);
extern "C" void func_005381A0(void);
extern "C" void func_00538210(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_00521690(void) {
    addiu sp, sp, -0x40
    addiu a2, zero, 0x14
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    sw zero, -0x426C(gp)
    lui a0, 0x8A
    daddu a1, s0, zero
    jal func_00527C80
    addiu a0, a0, -0x38E0
    lhu v0, 0x8(s0)
    bltzl v0, L005216D8
    srl v1, v0, 1
    mtc1 v0, $f0
    b L005216F0
    cvt.s.w $f1, $f0
L005216D8:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L005216F0:
    lhu v0, 0xC(s0)
    bltzl v0, L00521708
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00521720
    cvt.s.w $f0, $f0
L00521708:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00521720:
    nop
    nop
    div.s $f0, $f1, $f0
    lui v0, 0x8A
    swc1 $f0, -0x38A4(v0)
    lhu v0, 0xA(s0)
    bltzl v0, L0052174C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00521764
    cvt.s.w $f1, $f0
L0052174C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00521764:
    lhu v0, 0xE(s0)
    bltzl v0, L0052177C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00521794
    cvt.s.w $f0, $f0
L0052177C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00521794:
    nop
    nop
    div.s $f4, $f1, $f0
    lui a3, 0x8A
    lui t2, 0x43FA
    lui t1, 0x3F80
    lui v0, 0x8A
    lui t0, 0x8A
    sw t2, -0x38A8(v0)
    lui a2, 0x8A
    lui v1, 0x8A
    lui a1, 0x8A
    lui a0, 0x8A
    lui v0, 0x8A
    lwc1 $f3, -0x38A4(a3)
    mtc1 t2, $f0
    mtc1 t1, $f1
    div.s $f2, $f4, $f3
    mul.s $f3, $f3, $f0
    mul.s $f0, $f4, $f0
    swc1 $f2, -0x389C(a2)
    neg.s $f2, $f0
    div.s $f0, $f1, $f3
    swc1 $f0, -0x38B0(v1)
    div.s $f0, $f1, $f2
    swc1 $f4, -0x38A0(t0)
    swc1 $f3, -0x38C0(a1)
    swc1 $f2, -0x38BC(a0)
    nop
    swc1 $f0, -0x38AC(v0)
    lhu v0, 0xC(s0)
    bltzl v0, L00521824
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0052183C
    cvt.s.w $f0, $f0
L00521824:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0052183C:
    lui v0, 0x8A
    swc1 $f0, -0x3898(v0)
    lhu v0, 0xE(s0)
    bltzl v0, L0052185C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00521874
    cvt.s.w $f5, $f0
L0052185C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f5, $f0
    add.s $f5, $f5, $f5
L00521874:
    lui v0, 0x8A
    lui v1, 0x3F00
    swc1 $f5, -0x3894(v0)
    lui t4, 0x8A
    lui v0, 0x8A
    lui t6, 0x4700
    lwc1 $f0, -0x3898(v0)
    lui t3, 0x8A
    mtc1 v1, $f1
    lui t7, 0x4180
    mtc1 t6, $f3
    lui t5, 0x3F80
    mul.s $f7, $f1, $f5
    lui v1, 0x8A
    lui v0, 0x8A
    lui t2, 0x8A
    sw zero, -0x3884(v0)
    lui t9, 0x8A
    lui v0, 0x8A
    addiu t6, zero, -0x200
    sw zero, -0x387C(v0)
    lui t8, 0x8A
    mul.s $f8, $f1, $f0
    lui v0, 0x8A
    lui t0, 0x8A
    lui a1, 0x8A
    lui s0, 0x77
    lui t1, 0x8A
    lui a0, 0x8A
    lui a3, 0x8A
    lui a2, 0x8A
    mtc1 t5, $f1
    nop
    sub.s $f0, $f0, $f1
    swc1 $f0, -0x3888(t9)
    swc1 $f8, -0x38B8(t2)
    andi t9, zero, 0x1
    sub.s $f1, $f5, $f1
    lui t2, 0x8A
    lwc1 $f6, -0x38A4(t4)
    swc1 $f7, -0x38B4(v1)
    sub.s $f0, $f0, $f8
    lui v1, 0x8A
    lhu t4, -0x38D0(t2)
    swc1 $f0, -0x3868(v1)
    lui t2, 0x77
    lhu t2, -0x7370(t2)
    mtc1 t7, $f4
    sub.s $f0, $f1, $f7
    andi t7, t4, 0x1FF
    lui v1, 0x77
    and t2, t2, t6
    swc1 $f0, -0x3860(v0)
    swc1 $f1, -0x3880(t8)
    lui v0, 0x77
    lwc1 $f2, -0x38A0(t3)
    lbu v0, -0x7374(v0)
    mul.s $f0, $f4, $f6
    lui t8, 0x77
    or t3, t2, t7
    lui t2, 0x77
    sh t3, -0x7370(t2)
    lui t2, 0x8A
    addiu t3, zero, -0x10
    lhu t5, -0x38CE(t2)
    mtc1 zero, $f1
    nop
    swc1 $f0, -0x384C(t0)
    sub.s $f0, $f1, $f8
    lui t2, 0x77
    andi t4, t5, 0xF
    lbu s1, -0x736D(t2)
    mul.s $f5, $f8, $f6
    lui t2, 0x77
    and s2, s1, t3
    lbu s1, -0x736C(t2)
    or t2, s2, t4
    sb t2, -0x736D(s0)
    swc1 $f0, -0x3864(a1)
    adda.s $f1, $f3
    addiu t2, zero, -0x2
    msub.s $f0, $f4, $f5
    and s1, s1, t2
    swc1 $f0, -0x3850(t1)
    or s1, s1, t9
    sub.s $f0, $f1, $f7
    lui s0, 0x77
    lhu t9, -0x7378(s0)
    and t2, v0, t2
    lui v0, 0x77
    sb s1, -0x736C(t8)
    swc1 $f0, -0x385C(a0)
    and t6, t9, t6
    or t6, t6, t7
    lui s0, 0x77
    lbu t7, -0x7375(v1)
    mul.s $f0, $f7, $f2
    sh t6, -0x7378(s0)
    addiu t6, zero, 0x1
    and t3, t7, t3
    lui v1, 0x77
    or t3, t3, t4
    sw t6, -0x737C(v0)
    sb t3, -0x7375(v1)
    adda.s $f1, $f3
    msub.s $f0, $f4, $f0
    daddiu t3, zero, 0x1
    swc1 $f0, -0x3848(a3)
    lui v1, 0x77
    mul.s $f0, $f4, $f2
    or v0, t2, t3
    sb v0, -0x7374(v1)
    addiu v0, zero, 0x31
    bne t5, v0, L00521A50
    swc1 $f0, -0x3844(a2)
    lui v0, 0x416F
    ori v0, v0, 0xFFFE
    b L00521A5C
    dsll32 v0, v0, 0
L00521A50:
    lui v0, 0x40EF
    ori v0, v0, 0xFFE0
    dsll32 v0, v0, 0
L00521A5C:
    sd v0, -0x4298(gp)
    lui a0, 0x8A
    lui v0, 0x77
    lw a1, -0x426C(gp)
    lw v1, -0x737C(v0)
    addiu a0, a0, -0x3840
    addiu a2, zero, 0x4E
    lui v0, 0x77
    sll v1, v1, 3
    addiu v0, v0, -0x7380
    addu v0, v0, v1
    ld a3, 0x8(v0)
    addiu v1, a1, 0x1
    jal func_00538270
    sw v1, -0x426C(gp)
    lui v0, 0x77
    lw a1, -0x426C(gp)
    lw v1, -0x737C(v0)
    lui a0, 0x8A
    addiu a0, a0, -0x3840
    addiu a3, a1, 0x1
    lui v0, 0x77
    sll v1, v1, 3
    addiu v0, v0, -0x7380
    sw a3, -0x426C(gp)
    addu v0, v0, v1
    ld a3, 0x8(v0)
    jal func_00538270
    addiu a2, zero, 0x4F
    lw a2, -0x426C(gp)
    lui a0, 0x8A
    addiu a0, a0, -0x3840
    jal func_005381A0
    addiu a1, zero, 0xB0
    sw v0, -0x4270(gp)
    jal func_00538210
    daddu a0, v0, zero
    jal NnLibrary_Initialize
    nop
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

