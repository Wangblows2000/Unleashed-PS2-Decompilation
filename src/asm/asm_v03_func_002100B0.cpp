/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0020FF60(void);
extern "C" void func_00210000(void);
extern "C" void func_00539590(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_002100B0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x10(a2)
    mov.s $f20, $f12
    swc1 $f0, 0x0(a1)
    lwc1 $f0, 0x14(a2)
    swc1 $f0, 0x4(a1)
    lwc1 $f0, 0x18(a2)
    swc1 $f0, 0x8(a1)
    lwc1 $f0, 0x1C(a2)
    swc1 $f0, 0xC(a1)
    lwc1 $f1, 0x44(a0)
    lwc1 $f0, 0xC(a1)
    sub.s $f0, $f0, $f1
    swc1 $f0, 0xC(a1)
    jal func_00688688
    abs.s $f12, $f0
    ld a1, -0x7FD8(gp)
    jal func_00539590
    daddu a0, v0, zero
    beql v0, zero, L00210130
    lwc1 $f0, 0x4C(s3)
    sw zero, 0xC(s2)
    lwc1 $f0, 0x4C(s3)
L00210130:
    addiu v1, zero, 0x1
    swc1 $f0, 0x20(s2)
    lwc1 $f0, 0x50(s3)
    swc1 $f0, 0x2C(s2)
    lwc1 $f0, 0x54(s3)
    swc1 $f0, 0x24(s2)
    lwc1 $f0, 0x58(s3)
    swc1 $f0, 0x28(s2)
    sw zero, 0x1C(s2)
    sw zero, 0x18(s2)
    sw zero, 0x14(s2)
    sw zero, 0x10(s2)
    sw zero, 0x30(s2)
    lw a1, 0x28(s1)
    lb a0, 0x18(a1)
    bnel a0, v1, L0021017C
    daddu s0, zero, zero
    lb v1, 0x10(a1)
    addu s0, a1, v1
L0021017C:
    beql s0, zero, L0021030C
    lwc1 $f1, 0xC(s2)
    lbu a0, 0xD8(s0)
    xori v1, a0, 0x7
    sltiu v1, v1, 0x1
    bnez v1, L002101AC
    daddiu a1, zero, 0x1
    xori v1, a0, 0x6
    sltiu v1, v1, 0x1
    bnel v1, zero, L002101B0
    dsll32 v1, a1, 24
    daddu a1, zero, zero
L002101AC:
    dsll32 v1, a1, 24
L002101B0:
    dsra32 v1, v1, 24
    beql v1, zero, L002101DC
    lwc1 $f13, 0x130(s0)
    jal func_00210000
    daddu a0, s0, zero
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal func_0020FF60
    addiu a2, s2, 0x10
    b L002102A4
    lwc1 $f3, 0x14(s2)
L002101DC:
    lwc1 $f1, 0x120(s0)
    lwc1 $f12, 0x134(s0)
    lwc1 $f0, 0x124(s0)
    sub.s $f4, $f13, $f1
    sub.s $f2, $f12, $f0
    lwc1 $f3, 0x13C(s0)
    lwc1 $f0, 0x12C(s0)
    lwc1 $f11, 0x138(s0)
    lwc1 $f1, 0x128(s0)
    sub.s $f0, $f3, $f0
    sub.s $f1, $f11, $f1
    mul.s $f9, $f2, $f3
    mul.s $f8, $f1, $f3
    mul.s $f7, $f0, $f3
    lwc1 $f2, 0x170(s0)
    lwc1 $f1, 0x174(s0)
    mul.s $f10, $f4, $f3
    lwc1 $f0, 0x178(s0)
    mul.s $f6, $f3, $f2
    mul.s $f5, $f3, $f1
    mul.s $f4, $f3, $f0
    lwc1 $f2, 0x0(s1)
    lwc1 $f1, 0x4(s1)
    lwc1 $f0, 0x8(s1)
    sub.s $f3, $f2, $f13
    sub.s $f2, $f1, $f12
    sub.s $f1, $f0, $f11
    mula.s $f5, $f1
    msub.s $f0, $f4, $f2
    mula.s $f4, $f3
    msub.s $f1, $f6, $f1
    swc1 $f0, 0x10(s2)
    mula.s $f6, $f2
    msub.s $f0, $f5, $f3
    swc1 $f1, 0x14(s2)
    swc1 $f0, 0x18(s2)
    sw zero, 0x1C(s2)
    lwc1 $f0, 0x10(s2)
    add.s $f0, $f0, $f10
    swc1 $f0, 0x10(s2)
    lwc1 $f0, 0x14(s2)
    add.s $f0, $f0, $f9
    swc1 $f0, 0x14(s2)
    lwc1 $f0, 0x18(s2)
    add.s $f0, $f0, $f8
    swc1 $f0, 0x18(s2)
    lwc1 $f0, 0x1C(s2)
    add.s $f0, $f0, $f7
    swc1 $f0, 0x1C(s2)
    lwc1 $f3, 0x14(s2)
L002102A4:
    addiu v1, zero, 0x7
    lwc1 $f1, 0x4(s2)
    lwc1 $f5, 0x10(s2)
    lwc1 $f4, 0x0(s2)
    mula.s $f3, $f1
    lwc1 $f7, 0x18(s2)
    lwc1 $f6, 0x8(s2)
    madda.s $f5, $f4
    lwc1 $f0, 0xC(s2)
    mtc1 zero, $f2
    madd.s $f1, $f7, $f6
    adda.s $f2, $f0
    msub.s $f0, $f20, $f1
    swc1 $f0, 0xC(s2)
    lbu a0, 0xD8(s0)
    bne a0, v1, L002102F0
    addiu a1, s0, 0xD8
    addiu v1, zero, 0x2
    sw v1, 0x30(s2)
L002102F0:
    lbu a0, 0x0(a1)
    addiu v1, zero, 0x6
    bne a0, v1, L00210308
    nop
    addiu v1, zero, 0x1
    sw v1, 0x30(s2)
L00210308:
    lwc1 $f1, 0xC(s2)
L0021030C:
    lui v1, 0xB400
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0021038C
    ld ra, 0x50(sp)
    lwc1 $f2, 0x5C(s3)
    neg.s $f3, $f1
    lwc1 $f0, 0x10(s2)
    mul.s $f3, $f2, $f3
    mtc1 zero, $f2
    lwc1 $f1, 0x10(s1)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0x10(s2)
    lwc1 $f0, 0x14(s2)
    lwc1 $f1, 0x14(s1)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0x14(s2)
    lwc1 $f0, 0x18(s2)
    lwc1 $f1, 0x18(s1)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0x18(s2)
    lwc1 $f0, 0x1C(s2)
    lwc1 $f1, 0x1C(s1)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0x1C(s2)
    sw zero, 0xC(s2)
    ld ra, 0x50(sp)
L0021038C:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

