/* ASM FALLBACK: C attempts did not reproduce the original (same 8-byte branch-target nop padding as 0x0051CB80) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051CAF0(void) {
    cvt.w.s $f0, $f12
    sltiu at, a1, 0x2
    daddu t0, zero, zero
    mfc1 v1, $f0
    nop
    dsll32 v1, v1, 16
    bnez at, L0051CB60
    dsra32 v1, v1, 16
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    addu v1, t0, a1
L0051CB20:
    srl a3, v1, 1
    sll v1, a3, 3
    addu v1, a0, v1
    lwc1 $f1, 0x0(v1)
    c.lt.s $f0, $f1
    bc1t L0051CB48
    nop
    b L0051CB50
    daddu t0, a3, zero
    nop
L0051CB48:
    daddu a1, a3, zero
    nop
L0051CB50:
    subu v1, a1, t0
    sltiu at, v1, 0x2
    beql at, zero, L0051CB20
    addu v1, t0, a1
L0051CB60:
    sll v1, t0, 3
    addu v1, a0, v1
    lw v1, 0x4(v1)
    jr ra
    sw v1, 0x0(a2)
}
#pragma schedule on

