/* ASM FALLBACK: tail bool test emitted as beql by MW; original uses beqz to a shared return-0 block */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0048E7E0(void) {
    lw a1, 0x10(a0)
    b L48E820
    daddu a2, zero, zero
L48E7EC:
    sll v1, a2, 2
    addu v0, v0, v1
    lw v0, 0x0(v0)
    lw v0, 0x5C(v0)
    beql v0, zero, L48E810
    daddu v0, zero, zero
    lw v0, 0x424(v0)
    xori v0, v0, 0x2
    sltu v0, zero, v0
L48E810:
    beql v0, zero, L48E820
    addiu a2, a2, 0x1
    b L48E858
    addiu v0, zero, 0x1
L48E820:
    sltu v0, a2, a1
    bnel v0, zero, L48E7EC
    lw v0, 0xC(a0)
    lw v0, 0x28(a0)
    beql v0, zero, L48E858
    daddu v0, zero, zero
    lw v0, 0x424(v0)
    xori v0, v0, 0x2
    sltu v0, zero, v0
    beqz v0, L48E854
    nop
    b L48E858
    addiu v0, zero, 0x1
L48E854:
    daddu v0, zero, zero
L48E858:
    jr ra
    nop
}
