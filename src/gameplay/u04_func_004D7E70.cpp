/* ASM FALLBACK: beql operand order of the comparison not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_001F8060(void);
extern "C" asm void func_004D7E70(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_001F8060
    daddu s0, a1, zero
    lui v0, 0x88
    lw s2, -0x844(v0)
    jal func_001F8060
    daddu a0, s1, zero
    lw v0, 0x50(v0)
    beql v0, s2, L1
    lw v1, 0x10(s0)
    b L2
    daddu v0, zero, zero
L1:
    addiu a0, zero, 0x28
    addiu v0, zero, 0x1
    sw a0, 0x0(v1)
    lw v1, 0x6E0(s1)
    sw v1, 0x14(s0)
L2:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
