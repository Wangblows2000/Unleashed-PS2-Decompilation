/* ASM FALLBACK: 3 C attempts did not reproduce the original (colour packing address chain) */
#include "common.h"
extern "C" void func_00108500(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void NeParticle_Model_vfunc03(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    jal func_00108500
    addiu a0, zero, 0xC0
    daddu a0, v0, zero
    beqz a0, L00100068
    sw v0, 0x20(s1)
    daddu a1, s0, zero
    jal func_0067EB10
    addiu a2, zero, 0xC0
L00100068:
    beqz s2, L00100084
    nop
    beql s3, zero, L0010007C
    addiu v1, zero, 0x4
    addiu v1, zero, 0x3
L0010007C:
    b L00100094
    sw v1, 0x14(s1)
L00100084:
    beql s3, zero, L00100090
    addiu v1, zero, 0x2
    addiu v1, zero, 0x1
L00100090:
    sw v1, 0x14(s1)
L00100094:
    lw a0, 0x14(s1)
    addiu v1, zero, 0x4
    beql a0, v1, L00100360
    addiu a0, zero, 0x80
    addiu v1, zero, 0x3
    beql a0, v1, L001002C0
    addiu a0, zero, 0xA0
    addiu v1, zero, 0x2
    beql a0, v1, L00100140
    addiu a0, zero, 0x40
    addiu v1, zero, 0x1
    beql a0, v1, L001000D0
    addiu a0, zero, 0x60
    b L0010050C
    ld ra, 0x40(sp)
L001000D0:
    jal func_00108500
    nop
    beqz v0, L00100508
    nop
    daddu a2, zero, zero
L001000E4:
    sll v1, a2, 1
    addu v1, v1, a2
    sll a0, v1, 4
    addiu a2, a2, 0x1
    addu a1, s0, a0
    sll v1, v1, 3
    lwc1 $f0, 0x0(a1)
    addu a0, v0, v1
    slti v1, a2, 0x4
    swc1 $f0, 0x0(a0)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0x4(a0)
    lwc1 $f0, 0x8(a1)
    swc1 $f0, 0x8(a0)
    lwc1 $f0, 0x10(a1)
    swc1 $f0, 0xC(a0)
    lwc1 $f0, 0x14(a1)
    swc1 $f0, 0x10(a0)
    lwc1 $f0, 0x18(a1)
    bnez v1, L001000E4
    swc1 $f0, 0x14(a0)
    b L00100508
    sw v0, 0x18(s1)
L00100140:
    jal func_00108500
    nop
    beqz v0, L00100508
    nop
    lui a0, 0x437F
    daddu v1, zero, zero
    mtc1 a0, $f2
    lui t0, 0x8000
    lui a0, 0x4F00
    mtc1 a0, $f1
L00100168:
    sll a1, v1, 1
    sll a0, v1, 4
    addu a1, a1, v1
    addu a0, v0, a0
    sll a1, a1, 4
    addiu t1, a0, 0xC
    addu a2, s0, a1
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x0(a0)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0x4(a0)
    lwc1 $f0, 0x8(a2)
    swc1 $f0, 0x8(a0)
    lwc1 $f0, 0x10(a2)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1t L001001C0
    addiu a1, a2, 0x10
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    b L001001D8
    sll a0, a0, 24
L001001C0:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, t0
    sll a0, a0, 24
L001001D8:
    sw a0, 0x0(t1)
    lwc1 $f0, 0x4(a1)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1t L00100200
    addiu a3, a1, 0x4
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    b L00100218
    sll a1, a0, 16
L00100200:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, t0
    sll a1, a0, 16
L00100218:
    lw a0, 0x0(t1)
    or a0, a0, a1
    sw a0, 0x0(t1)
    lwc1 $f0, 0x4(a3)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1t L00100248
    addiu a2, a3, 0x4
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    b L00100260
    sll a1, a0, 8
L00100248:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, t0
    sll a1, a0, 8
L00100260:
    lw a0, 0x0(t1)
    or a0, a0, a1
    sw a0, 0x0(t1)
    lwc1 $f0, 0x4(a2)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1tl L00100290
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L001002A4
    lw a1, 0x0(t1)
L00100290:
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, t0
    lw a1, 0x0(t1)
L001002A4:
    addiu v1, v1, 0x1
    slti a0, v1, 0x4
    or a1, a1, a2
    bnez a0, L00100168
    sw a1, 0x0(t1)
    b L00100508
    sw v0, 0x18(s1)
L001002C0:
    jal func_00108500
    nop
    beqz v0, L00100508
    nop
    sw v0, 0x18(s1)
    addiu v1, v0, 0x80
    sw v1, 0x1C(s1)
    daddu a3, zero, zero
L001002E0:
    sll a0, a3, 1
    sll v1, a3, 5
    addu a1, a0, a3
    addu a0, v0, v1
    sll v1, a1, 4
    addu a2, s0, v1
    sll a1, a3, 2
    lwc1 $f0, 0x0(a2)
    addiu a3, a3, 0x1
    slti v1, a3, 0x4
    swc1 $f0, 0x0(a0)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0x4(a0)
    lwc1 $f0, 0x8(a2)
    swc1 $f0, 0x8(a0)
    lwc1 $f0, 0x10(a2)
    swc1 $f0, 0xC(a0)
    lwc1 $f0, 0x14(a2)
    swc1 $f0, 0x10(a0)
    lwc1 $f0, 0x18(a2)
    swc1 $f0, 0x14(a0)
    lw a0, 0x1C(s1)
    lwc1 $f0, 0x20(a2)
    addu a0, a0, a1
    swc1 $f0, 0x0(a0)
    lw a0, 0x1C(s1)
    lwc1 $f0, 0x24(a2)
    addu a0, a0, a1
    bnez v1, L001002E0
    swc1 $f0, 0x10(a0)
    b L00100508
    nop
L00100360:
    jal func_00108500
    nop
    beqz v0, L00100508
    nop
    lui a0, 0x437F
    sw v0, 0x18(s1)
    addiu v1, v0, 0x60
    daddu a1, zero, zero
    mtc1 a0, $f2
    sw v1, 0x1C(s1)
    lui a0, 0x4F00
    lui v1, 0x8000
    mtc1 a0, $f1
L00100394:
    sll a0, a1, 1
    addu a2, a0, a1
    sll a0, a2, 4
    addu a0, s0, a0
    sll a2, a2, 3
    lwc1 $f0, 0x0(a0)
    addu a2, v0, a2
    addiu a3, a0, 0x10
    swc1 $f0, 0x0(a2)
    lwc1 $f0, 0x4(a0)
    swc1 $f0, 0x4(a2)
    lwc1 $f0, 0x8(a0)
    swc1 $f0, 0x8(a2)
    lwc1 $f0, 0x10(a0)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1t L001003EC
    addiu t2, a2, 0xC
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L00100404
    sll a2, a2, 24
L001003EC:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v1
    sll a2, a2, 24
L00100404:
    sw a2, 0x0(t2)
    lwc1 $f0, 0x4(a3)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1t L0010042C
    addiu t1, a3, 0x4
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L00100444
    sll a3, a2, 16
L0010042C:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v1
    sll a3, a2, 16
L00100444:
    lw a2, 0x0(t2)
    or a2, a2, a3
    sw a2, 0x0(t2)
    lwc1 $f0, 0x4(t1)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1t L00100474
    addiu t0, t1, 0x4
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L0010048C
    sll a3, a2, 8
L00100474:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v1
    sll a3, a2, 8
L0010048C:
    lw a2, 0x0(t2)
    or a2, a2, a3
    sw a2, 0x0(t2)
    lwc1 $f0, 0x4(t0)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1tl L001004BC
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 t1, $f0
    b L001004D0
    lw a3, 0x0(t2)
L001004BC:
    cvt.w.s $f0, $f0
    mfc1 t1, $f0
    nop
    or t1, t1, v1
    lw a3, 0x0(t2)
L001004D0:
    sll t0, a1, 2
    addiu a1, a1, 0x1
    slti a2, a1, 0x4
    or a3, a3, t1
    sw a3, 0x0(t2)
    lw a3, 0x1C(s1)
    lwc1 $f0, 0x20(a0)
    addu a3, a3, t0
    swc1 $f0, 0x0(a3)
    lwc1 $f0, 0x24(a0)
    lw a0, 0x1C(s1)
    addu a0, a0, t0
    bnez a2, L00100394
    swc1 $f0, 0x10(a0)
L00100508:
    ld ra, 0x40(sp)
L0010050C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* NeParticle_Model_vfunc03 was func_00100020 (address 0x00100020); evidence: analysis/naming/names.csv */
