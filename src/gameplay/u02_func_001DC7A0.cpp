/* ASM FALLBACK: bool-to-int branch (bnel) after xori/andi folds to sltu in C (5 attempts) */
#include "common.h"
extern "C" f32 func_00188110();
#pragma schedule off
extern "C" asm s32 func_001DC7A0() {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal func_00188110
    nop
    lui v0, 0x3F80
    mtc1 v0, f1
    nop
    c.lt.s f0, f1
    bc1t @lt
    addiu v1, zero, 0x1
    daddu v1, zero, zero
@lt:
    xori v0, v1, 0x1
    andi v0, v0, 0xFF
    bnel v0, zero, @out
    addiu v0, zero, 0x1
    daddu v0, zero, zero
@out:
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
