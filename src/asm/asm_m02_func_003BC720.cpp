/* ASM FALLBACK: C attempts did not reproduce the original (recomputed compares and delay-slot duplicates in ring-index logic) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_003BC720(void) {
    lw a2, 0x8(a0)
    lw v1, 0x4(a0)
    slt at, v1, a2
    beql at, zero, L003BC764
    slt at, a2, v1
    slt at, a1, v1
    bnel at, zero, L003BC7DC
    addiu v0, zero, -0x1
    slt at, a1, a2
    beqz at, L003BC7D8
    nop
    addiu v0, a1, 0x1
    beq v0, a2, L003BC7D8
    nop
    b L003BC7DC
    nop
    slt at, a2, v1
L003BC764:
    bnel at, zero, L003BC784
    slt at, a1, v1
    lbu v0, 0xC(a0)
    beqz v0, L003BC7D8
    nop
    bne v1, a2, L003BC7D8
    nop
    slt at, a1, v1
L003BC784:
    bnez at, L003BC7B0
    nop
    lw v1, 0x0(a0)
    slt at, a1, v1
    beqz at, L003BC7B0
    nop
    addiu v0, a1, 0x1
    bne v0, v1, L003BC7DC
    nop
    b L003BC7DC
    daddu v0, zero, zero
L003BC7B0:
    bltz a1, L003BC7D8
    nop
    slt at, a1, a2
    beqz at, L003BC7D8
    nop
    addiu v0, a1, 0x1
    beq v0, a2, L003BC7D8
    nop
    b L003BC7DC
    nop
L003BC7D8:
    addiu v0, zero, -0x1
L003BC7DC:
    jr ra
    nop
}
#pragma schedule on

