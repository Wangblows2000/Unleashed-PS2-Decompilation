/* ASM FALLBACK: two-level range test (slti/bgtzl) branch layout not reproducible in C (8 attempts) */
#include "common.h"
#pragma schedule off
extern "C" asm s32 func_00405960(void* s) {
    lw a0, 0x4(a0)
    beql a0, zero, @out
    daddu v0, zero, zero
    lw v0, 0x0(a0)
    slti at, v0, 0x2
    bnez at, @low
    nop
    b @out
    daddu v0, zero, zero
@low:
    bgtzl v0, @set
    addiu v1, zero, 0x3
    b @out
    daddu v0, zero, zero
@set:
    addiu v0, zero, 0x1
    sw v1, 0x0(a0)
@out:
    jr ra
    nop
}
