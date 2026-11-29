/* ASM FALLBACK: C forms tried load the two fields in the opposite order or swap registers */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0010D4B0(void) {
    lw v1, 0xC(a0)
    lw v0, 0x10(a0)
    beql v1, v0, L0010D4C8
    daddu v0, zero, zero
    sw v0, 0xC(a0)
    addiu v0, zero, 0x1
L0010D4C8:
    jr ra
    nop
}
