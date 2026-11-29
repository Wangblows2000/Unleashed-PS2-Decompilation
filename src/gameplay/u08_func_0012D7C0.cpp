/* ASM FALLBACK: vector grow: register choice and branch form (sltu at/bnez, beql on zero capacity) not reproduced by C variants */
#include "common.h"
extern "C" void func_0013EAE0();
#pragma schedule off
extern "C" asm void func_0012D7C0(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v1, 0x4(a0)
    lw v0, 0x8(a0)
    sltu at, v1, v0
    bnez at, L_0012D810
    daddu s0, a1, zero
    sll s2, v1, 1
    beql s2, zero, L_0012D7F8
    addiu s2, zero, 0x4
L_0012D7F8:
    lw a0, 0x0(s1)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s2, 2
    sw v0, 0x0(s1)
    sw s2, 0x8(s1)
L_0012D810:
    lw v1, 0x4(s1)
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 2
    lw v0, 0x0(s1)
    addu v0, v0, v1
    beql v0, zero, L_0012D83C
    ld ra, 0x30(sp)
    lw v1, 0x0(s0)
    sw v1, 0x0(v0)
    ld ra, 0x30(sp)
L_0012D83C:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
