/* ASM FALLBACK: PMF call: original sets a0 before t9 and has a 0x30 frame; C forms differ */
#include "common.h"
extern "C" void func_001CEEB0(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_001C02F0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_001CEEB0
    lw a0, 0xC(a0)
    daddu a0, v0, zero
    jal func_0053A030
    daddu t9, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
