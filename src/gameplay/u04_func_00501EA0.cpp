/* ASM FALLBACK: t1 kept live across a call (callee register knowledge) not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_00501CA0(void);
extern int D_00873BD8;
extern int D_00873BDC;
extern "C" asm void func_00501EA0(void) {
    addiu sp, sp, -0x10
    daddu t1, a0, zero
    sd ra, 0x0(sp)
    la a1, D_00873BD8
    jal func_00501CA0
    la a2, D_00873BDC
    lw a1, D_00873BD8
    lw v1, D_00873BDC
    beql a1, v1, L1
    ld ra, 0x0(sp)
    addiu v1, a1, 0x20
    bne t1, v1, L2
    nop 
    lw v1, 0x0(a1)
    sw zero, 0x4(v1)
    lw a0, D_00873BD8
    lw v1, D_00873BDC
    lw a0, 0x0(a0)
    sw a0, D_00873BD8
    sw a1, 0x0(v1)
    lw v1, D_00873BDC
    sw v1, 0x4(a1)
    sw zero, 0x0(a1)
    sw a1, D_00873BDC
L2:
    ld ra, 0x0(sp)
L1:
    jr ra
    addiu sp, sp, 0x10
}
