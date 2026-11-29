/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0051A650(void) {
    sltiu at, a1, 0x2
    bnez at, L0051A6A0
    daddu t0, zero, zero
    addu v1, t0, a1
L0051A660:
    srl a3, v1, 1
    sll v1, a3, 4
    addu v1, a0, v1
    lwc1 $f0, 0x0(v1)
    c.lt.s $f12, $f0
    bc1t L0051A688
    nop
    b L0051A690
    daddu t0, a3, zero
    nop
L0051A688:
    daddu a1, a3, zero
    nop
L0051A690:
    subu v1, a1, t0
    sltiu at, v1, 0x2
    beql at, zero, L0051A660
    addu v1, t0, a1
L0051A6A0:
    sll v1, t0, 4
    addu a0, a0, v1
    lw v1, 0x4(a0)
    sw v1, 0x0(a2)
    lw v1, 0x8(a0)
    sw v1, 0x4(a2)
    lw v1, 0xC(a0)
    jr ra
    sw v1, 0x8(a2)
}
#pragma schedule on

