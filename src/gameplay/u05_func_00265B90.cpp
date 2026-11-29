/* ASM FALLBACK: MW allocates the first parameter to $s4; original keeps it in $s0 after the other four */
#include "common.h"
extern "C" void func_00516E40();
extern "C" void func_00517E30();
extern "C" void func_0067ECC8();
#pragma schedule off
extern "C" asm void func_00265B90(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    daddu s0, a0, zero
    daddu a1, zero, zero
    jal func_0067ECC8
    daddu a2, s4, zero
    sw s4, 0x0(s0)
    daddu a1, s2, zero
    addiu a0, s0, 0x8
    jal func_00517E30
    sw s3, 0x4(s0)
    addiu a0, s0, 0x14
    jal func_00516E40
    daddu a1, s1, zero
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
