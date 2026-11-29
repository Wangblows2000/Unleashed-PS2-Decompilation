/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051A5E0(void) {
    sltiu at, a1, 0x2
    bnez at, L0051A630
    daddu t0, zero, zero
    addu v1, t0, a1
L0051A5F0:
    srl a3, v1, 1
    sll v1, a3, 3
    addu v1, a0, v1
    lwc1 $f0, 0x0(v1)
    c.lt.s $f12, $f0
    bc1t L0051A618
    nop
    b L0051A620
    daddu t0, a3, zero
    nop
L0051A618:
    daddu a1, a3, zero
    nop
L0051A620:
    subu v1, a1, t0
    sltiu at, v1, 0x2
    beql at, zero, L0051A5F0
    addu v1, t0, a1
L0051A630:
    sll v1, t0, 3
    addu v1, a0, v1
    lw v1, 0x4(v1)
    jr ra
    sw v1, 0x0(a2)
}
#pragma schedule on

