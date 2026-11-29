/* ASM FALLBACK: MW fills the null-check branch as beql and picks v0 for the loop test; C attempts did not reproduce */
#include "common.h"
extern "C" void func_0051F120();
extern "C" void func_0051F1E0();
#pragma schedule off
extern "C" asm void func_004F6750(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw s1, 0x4(a1)
    b L4F67A0
    daddu s0, zero, zero
L4F6774:
    beqz a0, L4F678C
    nop
    jal func_0051F1E0
    nop
    jal func_0051F120
    daddu a0, s1, zero
L4F678C:
    bgezl v0, L4F679C
    addiu s1, s1, 0x50
    b L4F67B8
    ld ra, 0x30(sp)
L4F679C:
    addiu s0, s0, 0x1
L4F67A0:
    lw v1, 0x0(s2)
    slt v1, s0, v1
    bnel v1, zero, L4F6774
    lw a0, 0x34(s1)
    addiu v0, zero, 0x1
    ld ra, 0x30(sp)
L4F67B8:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
