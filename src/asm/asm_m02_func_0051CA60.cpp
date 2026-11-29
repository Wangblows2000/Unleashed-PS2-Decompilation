/* ASM FALLBACK: C attempts did not reproduce the original (same 8-byte branch-target nop padding as 0x0051CB80) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051CA60(void) {
    sltiu at, a1, 0x2
    bnez at, L0051CAB0
    daddu a3, zero, zero
    addu v0, a3, a1
L0051CA70:
    srl v1, v0, 1
    sll v0, v1, 3
    addu v0, a0, v0
    lwc1 $f0, 0x0(v0)
    c.lt.s $f12, $f0
    bc1t L0051CA98
    nop
    b L0051CAA0
    daddu a3, v1, zero
    nop
L0051CA98:
    daddu a1, v1, zero
    nop
L0051CAA0:
    subu v0, a1, a3
    sltiu at, v0, 0x2
    beql at, zero, L0051CA70
    addu v0, a3, a1
L0051CAB0:
    sll v0, a3, 3
    addu v0, a0, v0
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, -0x5698(gp)
    add.s $f0, $f1, $f0
    c.le.s $f12, $f0
    bc1tl L0051CADC
    lw v1, 0x4(v0)
    sw zero, 0x0(a2)
    b L0051CAE4
    daddu v0, zero, zero
L0051CADC:
    addiu v0, zero, 0x1
    sw v1, 0x0(a2)
L0051CAE4:
    jr ra
    nop
}
#pragma schedule on

