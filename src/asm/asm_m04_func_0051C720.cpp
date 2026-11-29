/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051C720(void) {
    cvt.w.s $f0, $f12
    daddu t1, a1, zero
    sltiu at, t1, 0x2
    daddu t2, zero, zero
    mfc1 v1, $f0
    nop
    dsll32 v1, v1, 16
    bnez at, L0051C798
    dsra32 v1, v1, 16
    dsll32 t0, v1, 16
    dsra32 t0, t0, 16
    addu v1, t2, t1
L0051C750:
    srl a3, v1, 1
    sll v1, a3, 1
    addu v1, v1, a3
    sll v1, v1, 2
    addu v1, a0, v1
    lh v1, 0x0(v1)
    slt v1, t0, v1
    bnez v1, L0051C780
    nop
    b L0051C788
    daddu t2, a3, zero
    nop
L0051C780:
    daddu t1, a3, zero
    nop
L0051C788:
    subu v1, t1, t2
    sltiu at, v1, 0x2
    beql at, zero, L0051C750
    addu v1, t2, t1
L0051C798:
    addiu v1, a1, -0x1
    sll a1, t2, 1
    slt v1, t2, v1
    addu a1, a1, t2
    sll a1, a1, 2
    bnez v1, L0051C7C0
    addu a3, a0, a1
    lh v1, 0x2(a3)
    b L0051C880
    sh v1, 0x0(a2)
L0051C7C0:
    lh a1, 0x0(a3)
    lwc1 $f6, 0x10(a3)
    lwc1 $f5, 0x8(a3)
    lh a0, 0xC(a3)
    lh t0, 0x2(a3)
    mtc1 zero, $f3
    mtc1 a1, $f0
    lh v1, 0xE(a3)
    cvt.s.w $f0, $f0
    subu a1, a0, a1
    lui a0, 0x4000
    subu v1, v1, t0
    dsll32 a3, v1, 16
    dsra32 a3, a3, 16
    sll v1, a3, 1
    mtc1 a1, $f1
    addu v1, v1, a3
    cvt.s.w $f8, $f1
    negu a1, a3
    sll a1, a1, 1
    sub.s $f0, $f12, $f0
    div.s $f7, $f0, $f8
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    adda.s $f3, $f0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f4, $f5, $f6
    madd.s $f4, $f8, $f4
    mtc1 t0, $f0
    mtc1 a0, $f2
    nop
    adda.s $f3, $f6
    madd.s $f2, $f2, $f5
    adda.s $f3, $f1
    msuba.s $f8, $f2
    madd.s $f1, $f4, $f7
    mula.s $f7, $f1
    cvt.s.w $f0, $f0
    madd.s $f1, $f8, $f5
    adda.s $f3, $f0
    madd.s $f0, $f7, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sh v1, 0x0(a2)
L0051C880:
    jr ra
    nop
}
#pragma schedule on

