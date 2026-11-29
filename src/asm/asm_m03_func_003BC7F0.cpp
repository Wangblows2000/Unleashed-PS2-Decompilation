/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_003BC7F0(void) {
    lw a2, 0x8(a0)
    lw v1, 0x4(a0)
    slt at, v1, a2
    beql at, zero, L003BC838
    slt at, a2, v1
    slt at, a1, v1
    bnel at, zero, L003BC8C8
    addiu v0, zero, -0x1
    slt at, a1, a2
    beqz at, L003BC8C4
    nop
    addiu v0, a1, -0x1
    slt v1, v0, v1
    bnez v1, L003BC8C4
    nop
    b L003BC8C8
    nop
    slt at, a2, v1
L003BC838:
    bnel at, zero, L003BC858
    slt at, a1, v1
    lbu v0, 0xC(a0)
    beqz v0, L003BC8C4
    nop
    bne v1, a2, L003BC8C4
    nop
    slt at, a1, v1
L003BC858:
    bnez at, L003BC888
    nop
    lw v0, 0x0(a0)
    slt at, a1, v0
    beqz at, L003BC888
    nop
    addiu v0, a1, -0x1
    slt v1, v0, v1
    bnez v1, L003BC8C4
    nop
    b L003BC8C8
    nop
L003BC888:
    bltz a1, L003BC8C4
    nop
    slt at, a1, a2
    beqz at, L003BC8C4
    nop
    addiu v0, a1, -0x1
    bgez v0, L003BC8C8
    nop
    lw v0, 0x0(a0)
    addiu v0, v0, -0x1
    slt v1, v0, v1
    bnez v1, L003BC8C4
    nop
    b L003BC8C8
    nop
L003BC8C4:
    addiu v0, zero, -0x1
L003BC8C8:
    jr ra
    nop
}
#pragma schedule on

