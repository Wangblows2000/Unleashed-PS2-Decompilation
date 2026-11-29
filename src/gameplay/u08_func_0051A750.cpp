/* ASM FALLBACK: binary search with non-likely branches, nop fillers and repeated sign extension not produced by optimised C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051A750(void) {
    cvt.w.s f0, f12
    sltiu at, a1, 0x2
    daddu t1, zero, zero
    mfc1 v1, f0
    nop
    dsll32 v1, v1, 16
    bnez at, L_0051A7B8
    dsra32 v1, v1, 16
    dsll32 t0, v1, 16
    dsra32 t0, t0, 16
    addu v1, t1, a1
L_0051A77C:
    srl a3, v1, 1
    sll v1, a3, 3
    addu v1, a0, v1
    lh v1, 0x0(v1)
    slt v1, t0, v1
    bnez v1, L_0051A7A0
    nop
    b L_0051A7A8
    daddu t1, a3, zero
L_0051A7A0:
    daddu a1, a3, zero
    nop
L_0051A7A8:
    subu v1, a1, t1
    sltiu at, v1, 0x2
    beql at, zero, L_0051A77C
    addu v1, t1, a1
L_0051A7B8:
    sll v1, t1, 3
    addu a0, a0, v1
    lh v1, 0x2(a0)
    sh v1, 0x0(a2)
    lh v1, 0x4(a0)
    sh v1, 0x2(a2)
    lh v1, 0x6(a0)
    jr ra
    sh v1, 0x4(a2)
}
