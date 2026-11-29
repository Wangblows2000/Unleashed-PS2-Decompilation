/* ASM FALLBACK: compiler folds the ==0 test to sltiu; original keeps branches (4 C attempts) */
#include "common.h"
extern "C" void* D_00873298;
extern "C" s32 func_002DB3C0(void*, s32);
#pragma schedule off
extern "C" asm s32 func_00404370(s32, s32* a) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    lw a0, D_00873298
    beql a0, zero, @out
    daddu v0, zero, zero
    jal func_002DB3C0
    lw a1, 0x0(a1)
    bnez v0, @zero
    nop
    b @out
    addiu v0, zero, 0x1
@zero:
    daddu v0, zero, zero
@out:
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
