/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051AC90(void) {
    cvt.w.s $f0, $f12
    daddu t1, a1, zero
    sltiu at, t1, 0x2
    daddu t2, zero, zero
    mfc1 v1, $f0
    nop
    dsll32 v1, v1, 16
    bnez at, L0051AD00
    dsra32 v1, v1, 16
    dsll32 t0, v1, 16
    dsra32 t0, t0, 16
    addu v1, t2, t1
L0051ACC0:
    srl a3, v1, 1
    sll v1, a3, 3
    addu v1, a0, v1
    lh v1, 0x0(v1)
    slt v1, t0, v1
    bnez v1, L0051ACE8
    nop
    b L0051ACF0
    daddu t2, a3, zero
    nop
L0051ACE8:
    daddu t1, a3, zero
    nop
L0051ACF0:
    subu v1, t1, t2
    sltiu at, v1, 0x2
    beql at, zero, L0051ACC0
    addu v1, t2, t1
L0051AD00:
    addiu v1, a1, -0x1
    slt a1, t2, v1
    sll v1, t2, 3
    bnez a1, L0051AD30
    addu v1, a0, v1
    lh a0, 0x2(v1)
    sh a0, 0x0(a2)
    lh a0, 0x4(v1)
    sh a0, 0x2(a2)
    lh v1, 0x6(v1)
    b L0051ADDC
    sh v1, 0x4(a2)
L0051AD30:
    lh t0, 0x8(v1)
    lui a0, 0x4780
    mtc1 a0, $f0
    lh a3, 0x0(v1)
    lh a1, 0xA(v1)
    mtc1 t0, $f1
    lh a0, 0x2(v1)
    cvt.s.w $f1, $f1
    subu a3, a3, t0
    subu a0, a0, a1
    dsll32 a0, a0, 16
    dsra32 a0, a0, 16
    sub.s $f1, $f12, $f1
    mul.s $f1, $f0, $f1
    mtc1 a3, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    mult a0, a3, a0
    sra a0, a0, 16
    addu a0, a1, a0
    sh a0, 0x0(a2)
    lh a1, 0xC(v1)
    lh a0, 0x4(v1)
    subu a0, a0, a1
    dsll32 a0, a0, 16
    dsra32 a0, a0, 16
    mult1 a0, a3, a0
    sra a0, a0, 16
    addu a0, a1, a0
    sh a0, 0x2(a2)
    lh a0, 0xE(v1)
    lh v1, 0x6(v1)
    subu v1, v1, a0
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    mult v1, a3, v1
    sra v1, v1, 16
    addu v1, a0, v1
    sh v1, 0x4(a2)
L0051ADDC:
    jr ra
    nop
}
#pragma schedule on

