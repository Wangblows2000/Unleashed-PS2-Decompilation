/* ASM FALLBACK: register choice (v0/v1) for the advance-and-clamp not reproducible in C (4 attempts) */
#include "common.h"
extern "C" void func_002B8200(void*);
#pragma schedule off
extern "C" asm void func_002B8070(void* s) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_002B8200
    daddu s0, a0, zero
    lw v0, 0x8(s0)
    addiu v1, v0, 0x4
    sw v1, 0x8(s0)
    lw v0, 0x10(s0)
    sltu at, v0, v1
    beql at, zero, @out
    ld ra, 0x10(sp)
    sw v0, 0x8(s0)
    ld ra, 0x10(sp)
@out:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
