/* ASM FALLBACK: reload of the count field and at-register compares not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_0013EAE0(void);
extern "C" asm void func_00117960(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a1, 0x20(a0)
    lw a0, 0x1C(a0)
    srl v1, a1, 2
    sltu at, v1, a0
    bnel at, zero, L1
    ld ra, 0x20(sp)
    lw s0, 0x1C(s1)
    sltiu at, s0, 0x5
    bnez at, L2
    nop 
    beql s0, zero, L3
    addiu s0, zero, 0x4
L3:
    lw a0, 0x18(s1)
    sll a1, a1, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x18(s1)
    sw s0, 0x20(s1)
L2:
    ld ra, 0x20(sp)
L1:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
