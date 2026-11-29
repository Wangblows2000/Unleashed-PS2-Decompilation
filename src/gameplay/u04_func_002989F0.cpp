/* ASM FALLBACK: temporary register assignment of the element address not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_002989F0(void) {
    lw a1, 0x2C(a0)
    addiu v1, zero, 0x4
    bne a1, v1, L1
    nop 
    lw t0, 0x228(a0)
    addiu a3, a0, 0x1E0
    lw t1, 0x20(a0)
    addiu a1, zero, 0x8
    lw v1, 0x1D0(a0)
    sll a2, t0, 2
    addu a2, a2, t0
    sll a2, a2, 4
    addu t0, a2, t1
    sw v1, 0x200(t0)
    addiu a2, t0, 0x210
    lw v1, 0x1D4(a0)
    sw v1, 0x204(t0)
L2:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L2
    addiu a2, a2, 0x8
L1:
    jr ra
    nop 
}
