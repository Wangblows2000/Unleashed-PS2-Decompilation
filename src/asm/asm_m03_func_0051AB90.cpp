/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051AB90(void) {
    cvt.w.s $f0, $f12
    daddu t1, a1, zero
    sltiu at, t1, 0x2
    daddu t2, zero, zero
    mfc1 v1, $f0
    nop
    dsll32 v1, v1, 16
    bnez at, L0051AC00
    dsra32 v1, v1, 16
    dsll32 t0, v1, 16
    dsra32 t0, t0, 16
    addu v1, t2, t1
L0051ABC0:
    srl a3, v1, 1
    sll v1, a3, 2
    addu v1, a0, v1
    lh v1, 0x0(v1)
    slt v1, t0, v1
    bnez v1, L0051ABE8
    nop
    b L0051ABF0
    daddu t2, a3, zero
    nop
L0051ABE8:
    daddu t1, a3, zero
    nop
L0051ABF0:
    subu v1, t1, t2
    sltiu at, v1, 0x2
    beql at, zero, L0051ABC0
    addu v1, t2, t1
L0051AC00:
    addiu v1, a1, -0x1
    sll a1, t2, 2
    slt v1, t2, v1
    bnez v1, L0051AC20
    addu t0, a0, a1
    lh v1, 0x2(t0)
    b L0051AC84
    sh v1, 0x0(a2)
L0051AC20:
    lh a1, 0x4(t0)
    lui v1, 0x4780
    mtc1 v1, $f0
    lh a0, 0x0(t0)
    lh a3, 0x6(t0)
    mtc1 a1, $f1
    lh v1, 0x2(t0)
    cvt.s.w $f1, $f1
    subu a0, a0, a1
    subu v1, v1, a3
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    sub.s $f1, $f12, $f1
    mul.s $f1, $f0, $f1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    mult v1, a0, v1
    sra v1, v1, 16
    addu v1, a3, v1
    sh v1, 0x0(a2)
L0051AC84:
    jr ra
    nop
}
#pragma schedule on

