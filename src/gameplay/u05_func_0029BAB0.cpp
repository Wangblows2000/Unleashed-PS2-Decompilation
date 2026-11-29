/* ASM FALLBACK: MW inverts the float-compare branch for the early return true; C attempts did not reproduce the bc1fl layout */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0029BAB0(void) {
    lbu v0, 0x2720(a1)
    beql v0, zero, L29BAD8
    lbu v1, 0x4A(a0)
    lbu v1, 0x4A(a0)
    lw v0, 0x13BC(a1)
    slt v0, v1, v0
    bnel v0, zero, L29BAF4
    lwc1 f1, 0x444(a1)
    b L29BB24
    daddu v0, zero, zero
L29BAD8:
    lw v0, 0x13B8(a1)
    slt v0, v1, v0
    bnez v0, L29BAF0
    nop
    b L29BB24
    daddu v0, zero, zero
L29BAF0:
    lwc1 f1, 0x444(a1)
L29BAF4:
    mtc1 zero, f0
    nop
    c.lt.s f1, f0
    bc1fl L29BB24
    addiu v0, zero, 0x1
    lwc1 f1, 0x14B0(a1)
    lwc1 f0, 0x13B0(a1)
    c.lt.s f1, f0
    bc1f L29BB20
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L29BB20:
    andi v0, v0, 0xFF
L29BB24:
    jr ra
    nop
}
