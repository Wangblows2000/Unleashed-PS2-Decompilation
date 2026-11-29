/* ASM FALLBACK: non-MW code generation (uses $at for sltiu, GCC-style); MW C cannot reproduce */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051A6D0(void) {
    cvt.w.s f0, f12
    sltiu at, a1, 0x2
    daddu t1, zero, zero
    mfc1 v1, f0
    nop
    dsll32 v1, v1, 16
    bnez at, L51A738
    dsra32 v1, v1, 16
    dsll32 t0, v1, 16
    dsra32 t0, t0, 16
    addu v1, t1, a1
L51A6FC:
    srl a3, v1, 1
    sll v1, a3, 2
    addu v1, a0, v1
    lh v1, 0x0(v1)
    slt v1, t0, v1
    bnez v1, L51A720
    nop
    b L51A728
    daddu t1, a3, zero
L51A720:
    daddu a1, a3, zero
    nop
L51A728:
    subu v1, a1, t1
    sltiu at, v1, 0x2
    beql at, zero, L51A6FC
    addu v1, t1, a1
L51A738:
    sll v1, t1, 2
    addu v1, a0, v1
    lh v1, 0x2(v1)
    jr ra
    sh v1, 0x0(a2)
}
