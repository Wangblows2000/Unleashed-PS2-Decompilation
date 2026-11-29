/* ASM FALLBACK: daddiu bool constant and index addu order not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_006AD360(void);
extern "C" void func_006AD3C8(void);
extern "C" asm void func_002C3240(void) {
    addiu sp, sp, -0x30
    sll v0, a1, 2
    sd ra, 0x20(sp)
    addu v0, v0, a1
    sq s1, 0x10(sp)
    sll v0, v0, 2
    addu v0, v0, a0
    sq s0, 0x0(sp)
    lw a0, 0x18(v0)
    beqz a0, L1
    addiu s1, v0, 0x18
    jal func_006AD360
    nop 
    lw a0, 0x0(s1)
    jal func_006AD3C8
    daddu s0, v0, zero
    beql s0, zero, L2
    daddu v0, zero, zero
    b L2
    daddiu v0, zero, 0x1
L1:
    daddu v0, zero, zero
L2:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
