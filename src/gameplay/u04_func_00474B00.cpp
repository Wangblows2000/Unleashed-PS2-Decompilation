/* ASM FALLBACK: counter compare register choice (at vs v1) not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00474B00(void) {
    addiu sp, sp, -0x20
    addiu a2, zero, 0x3
    addiu a3, sp, 0x0
L1:
    lw v1, 0x0(a1)
    addiu a2, a2, -0x1
    lw v0, 0x4(a1)
    sw v1, 0x0(a3)
    sw v0, 0x4(a3)
    addiu a1, a1, 0x8
    bgtz a2, L1
    addiu a3, a3, 0x8
    lw v0, 0x5AC(a0)
    addiu v0, v0, 0x1
    sltiu at, v0, 0x3
    bnez at, L2
    sw v0, 0x5AC(a0)
    sw zero, 0x5AC(a0)
    b L3
    daddu v0, zero, zero
L2:
    sll v0, v0, 2
    addu v0, v0, sp
    lwc1 $f0, 0xC(v0)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
L3:
    jr ra
    addiu sp, sp, 0x20
}
