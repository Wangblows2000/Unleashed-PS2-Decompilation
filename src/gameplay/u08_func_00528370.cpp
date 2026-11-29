/* ASM FALLBACK: non-likely branches and unfolded size constants (li+addu) not produced by optimised C variants */
#include "common.h"
extern "C" s32 D_00873E48;
#pragma schedule off
extern "C" asm void func_00528370(void) {
    lw a3, 0x4(a0)
    daddu a2, zero, zero
    lw v1, 0x0(a0)
    daddu a1, zero, zero
    blez v1, L_005283B8
    daddu a0, zero, zero
L_00528388:
    lw v0, 0x4C(a3)
    andi v0, v0, 0x600
    bnez v0, L_005283A0
    nop
    lw v0, 0x3C(a3)
    addu a2, a2, v0
L_005283A0:
    addiu a0, a0, 0x1
    slt v0, a0, v1
    addiu a1, a1, 0x1
    bnez v0, L_00528388
    addiu a3, a3, 0x50
    nop
L_005283B8:
    lw v1, D_00873E48
    addiu v0, zero, 0x1
    bne v1, v0, L_005283DC
    addiu a0, zero, 0x10
    addiu v0, a1, 0x1
    addiu v1, zero, 0x40
    sll v0, v0, 4
    b L_005283E4
    addu v0, v1, v0
L_005283DC:
    sll v0, a1, 2
    addu v0, a0, v0
L_005283E4:
    addiu v1, v0, 0x3F
    addiu v0, zero, -0x40
    and v0, v1, v0
    jr ra
    addu v0, v0, a2
}
