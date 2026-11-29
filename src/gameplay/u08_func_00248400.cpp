/* ASM FALLBACK: saved-register assignment of base-pointer vs call result swapped (s0/s1) in all C variants */
#include "common.h"
extern "C" void func_001EF220();
extern "C" void func_001EF2D0();
#pragma schedule off
extern "C" asm void func_00248400(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    beqz s2, L_00248424
    daddu s1, s2, zero
    addiu s1, s1, 0x20
L_00248424:
    jal func_001EF220
    daddu a0, s2, zero
    daddu s0, v0, zero
    jal func_001EF2D0
    daddu a0, s2, zero
    lw t9, 0x17A8(s2)
    daddu a1, s0, zero
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a0, s2, 0x1680
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu t0, zero, zero
    mtc1 zero, f1
    nop
    c.le.s f0, f1
    bc1tl L_00248470
    daddu v0, zero, zero
    addiu v0, zero, 0x1
L_00248470:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
