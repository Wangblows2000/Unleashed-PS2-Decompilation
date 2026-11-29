/* ASM FALLBACK: void function with non-tail call and 0x10 frame; C forms tail-call */
#include "common.h"
extern "C" void func_00548D60(void);
#pragma schedule off
extern "C" asm void func_0053C240(void) {
    addiu sp, sp, -0x10
    addiu a0, a0, 0x8
    sd ra, 0x0(sp)
    lw a1, 0x0(a1)
    jal func_00548D60
    daddu a2, zero, zero
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
