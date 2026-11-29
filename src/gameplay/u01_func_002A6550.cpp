/* ASM FALLBACK: out-param local at sp+0x30 in a 0x40 frame; C forms give a smaller frame */
#include "common.h"
extern "C" void func_002A6590(void);
extern "C" void func_002A6600(void);
#pragma schedule off
extern "C" asm void func_002A6550(void) {
    addiu sp, sp, -0x40
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_002A6600
    addiu a0, sp, 0x30
    daddu a0, s0, zero
    jal func_002A6590
    daddu a1, v0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
