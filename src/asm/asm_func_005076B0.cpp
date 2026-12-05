/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_00538290(void);
extern "C" void func_00538330(void);
extern "C" void func_00538340(void);
#pragma schedule off
extern "C" asm void func_005076B0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x70(sp)
    sq s3, 0x60(sp)
    sq s2, 0x50(sp)
    daddu s3, t1, zero
    sq s1, 0x40(sp)
    daddu s2, t2, zero
    sq s0, 0x30(sp)
    swc1 $f28, 0x20(sp)
    lw v0, 0x80(sp)
    swc1 $f27, 0x1C(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    bltz v0, L00507708
    swc1 $f20, 0x0(sp)
    mtc1 v0, $f0
    b L00507724
    cvt.s.w $f28, $f0
L00507708:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f28, $f0
    add.s $f28, $f28, $f28
L00507724:
    lw v1, 0x0(a3)
    addu v0, t0, s2
    divu v1, v0
    mflo s0
    bltzl t0, L00507748
    srl a0, t0, 1
    mtc1 t0, $f0
    b L00507760
    cvt.s.w $f27, $f0
L00507748:
    andi v0, t0, 0x1
    or a0, a0, v0
    mtc1 a0, $f0
    nop
    cvt.s.w $f27, $f0
    add.s $f27, $f27, $f27
L00507760:
    lw v0, 0x4(a3)
    bltzl v0, L00507778
    srl a3, v0, 1
    mtc1 v0, $f0
    b L00507790
    cvt.s.w $f26, $f0
L00507778:
    andi a0, v0, 0x1
    or a3, a3, a0
    mtc1 a3, $f0
    nop
    cvt.s.w $f26, $f0
    add.s $f26, $f26, $f26
L00507790:
    lw a0, 0x0(a2)
    bltzl a0, L005077A8
    srl a3, a0, 1
    mtc1 a0, $f0
    b L005077C0
    cvt.s.w $f1, $f0
L005077A8:
    andi a0, a0, 0x1
    or a3, a3, a0
    mtc1 a3, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L005077C0:
    lui a3, 0x4000
    lui a0, 0xBF80
    mtc1 a3, $f0
    nop
    div.s $f3, $f1, $f0
    nop
    nop
    mtc1 a0, $f2
    bltzl t3, L005077F4
    srl a3, t3, 1
    mtc1 t3, $f0
    b L0050780C
    cvt.s.w $f1, $f0
L005077F4:
    andi a0, t3, 0x1
    or a3, a3, a0
    mtc1 a3, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0050780C:
    lw a3, 0x4(a2)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    bltz a3, L00507830
    madd.s $f25, $f2, $f3
    mtc1 a3, $f0
    b L0050784C
    cvt.s.w $f1, $f0
L00507830:
    srl a2, a3, 1
    andi a0, a3, 0x1
    or a2, a2, a0
    mtc1 a2, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0050784C:
    lui a2, 0x4000
    lui a0, 0xBF80
    mtc1 a2, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 a0, $f0
    bltz t0, L0050787C
    mul.s $f24, $f0, $f1
    mtc1 t0, $f0
    b L00507898
    cvt.s.w $f23, $f0
L0050787C:
    srl a2, t0, 1
    andi a0, t0, 0x1
    or a2, a2, a0
    mtc1 a2, $f0
    nop
    cvt.s.w $f23, $f0
    add.s $f23, $f23, $f23
L00507898:
    bltzl a3, L005078AC
    srl a2, a3, 1
    mtc1 a3, $f0
    b L005078C4
    cvt.s.w $f22, $f0
L005078AC:
    andi a0, a3, 0x1
    or a2, a2, a0
    mtc1 a2, $f0
    nop
    cvt.s.w $f22, $f0
    add.s $f22, $f22, $f22
L005078C4:
    sltiu at, v0, 0x101
    mtc1 zero, $f21
    beql at, zero, L005078E4
    lui v0, 0x4400
    lui v0, 0x4380
    mtc1 v0, $f20
    b L005078EC
    sltiu at, v1, 0x101
L005078E4:
    mtc1 v0, $f20
    sltiu at, v1, 0x101
L005078EC:
    beql at, zero, L00507904
    sltiu at, v1, 0x201
    lui v0, 0x4380
    mtc1 v0, $f21
    b L00507930
    sll v0, s0, 6
L00507904:
    beql at, zero, L0050791C
    sltiu at, v1, 0x401
    lui v0, 0x4400
    mtc1 v0, $f21
    b L0050792C
    nop
L0050791C:
    beqz at, L0050792C
    nop
    lui v0, 0x4480
    mtc1 v0, $f21
L0050792C:
    sll v0, s0, 6
L00507930:
    daddu a0, a1, zero
    addiu a1, v0, 0x50
    jal func_00538290
    daddu a2, zero, zero
    daddu s1, v0, zero
    daddu a1, zero, zero
    jal func_00538330
    daddu a0, s1, zero
    lui t3, 0x3E80
    sll a0, s0, 1
    mtc1 t3, $f3
    lui v1, 0x2003
    add.s $f6, $f26, $f3
    dsll32 a1, a0, 0
    ori v1, v1, 0x4000
    lui a2, 0x3F00
    dsll32 a0, v1, 0
    lui t1, 0x4180
    ori v1, zero, 0x8000
    lui t0, 0x4500
    div.s $f3, $f3, $f20
    or v1, v1, a0
    dsrl32 a1, a1, 0
    addiu a0, zero, 0x42
    or v1, a1, v1
    lui t2, 0x3F80
    sd v1, 0x0(v0)
    addiu a1, v0, 0x10
    sd a0, 0x8(v0)
    lui v1, 0xBF80
    lui v0, 0xFFF
    lui a3, 0x8000
    andi a0, s2, 0x1
    mtc1 v1, $f0
    mtc1 a2, $f4
    lui v1, 0x4F00
    mul.s $f5, $f0, $f22
    ori a2, v0, 0xFFFF
    andi v0, s3, 0x1
    div.s $f9, $f6, $f20
    mtc1 t1, $f2
    mtc1 t0, $f1
    mtc1 v1, $f0
    nop
    mtc1 s2, $f8
    mtc1 s3, $f7
    b L00507B78
    nop
L005079F0:
    nop
    div.s $f6, $f6, $f21
    swc1 $f6, 0x0(a1)
    add.s $f6, $f1, $f25
    mul.s $f6, $f2, $f6
    swc1 $f3, 0x4(a1)
    sw t2, 0x8(a1)
    c.le.s $f0, $f6
    bc1t L00507A28
    sw t2, 0xC(a1)
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    b L00507A40
    add.s $f6, $f1, $f24
L00507A28:
    sub.s $f6, $f6, $f0
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    nop
    or v1, v1, a3
    add.s $f6, $f1, $f24
L00507A40:
    mul.s $f6, $f2, $f6
    c.le.s $f0, $f6
    bc1t L00507A60
    sw v1, 0x10(a1)
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    b L00507A78
    add.s $f28, $f28, $f27
L00507A60:
    sub.s $f6, $f6, $f0
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    nop
    or v1, v1, a3
    add.s $f28, $f28, $f27
L00507A78:
    sw v1, 0x14(a1)
    sw a2, 0x18(a1)
    sw zero, 0x1C(a1)
    add.s $f6, $f28, $f4
    div.s $f6, $f6, $f21
    swc1 $f6, 0x20(a1)
    add.s $f25, $f25, $f23
    add.s $f6, $f1, $f25
    mul.s $f6, $f2, $f6
    swc1 $f9, 0x24(a1)
    sw t2, 0x28(a1)
    add.s $f24, $f24, $f22
    c.le.s $f0, $f6
    bc1t L00507AC4
    sw t2, 0x2C(a1)
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    b L00507ADC
    add.s $f6, $f1, $f24
L00507AC4:
    sub.s $f6, $f6, $f0
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    nop
    or v1, v1, a3
    add.s $f6, $f1, $f24
L00507ADC:
    mul.s $f6, $f2, $f6
    c.le.s $f0, $f6
    bc1t L00507AFC
    sw v1, 0x30(a1)
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    b L00507B14
    sw v1, 0x34(a1)
L00507AFC:
    sub.s $f6, $f6, $f0
    cvt.w.s $f6, $f6
    mfc1 v1, $f6
    nop
    or v1, v1, a3
    sw v1, 0x34(a1)
L00507B14:
    add.s $f24, $f24, $f5
    sw a2, 0x38(a1)
    sw zero, 0x3C(a1)
    bltz s2, L00507B30
    addiu a1, a1, 0x40
    b L00507B48
    cvt.s.w $f6, $f8
L00507B30:
    srl v1, s2, 1
    or v1, v1, a0
    mtc1 v1, $f6
    nop
    cvt.s.w $f6, $f6
    add.s $f6, $f6, $f6
L00507B48:
    bltz s3, L00507B58
    add.s $f28, $f28, $f6
    b L00507B70
    cvt.s.w $f6, $f7
L00507B58:
    srl v1, s3, 1
    or v1, v1, v0
    mtc1 v1, $f6
    nop
    cvt.s.w $f6, $f6
    add.s $f6, $f6, $f6
L00507B70:
    add.s $f25, $f25, $f6
    addiu s0, s0, -0x1
L00507B78:
    bnel s0, zero, L005079F0
    add.s $f6, $f28, $f4
    jal func_00538340
    daddu a0, s1, zero
    daddu v0, s1, zero
    ld ra, 0x70(sp)
    lq s3, 0x60(sp)
    lwc1 $f28, 0x20(sp)
    lq s2, 0x50(sp)
    lwc1 $f27, 0x1C(sp)
    lq s1, 0x40(sp)
    lwc1 $f26, 0x18(sp)
    lq s0, 0x30(sp)
    lwc1 $f25, 0x14(sp)
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

