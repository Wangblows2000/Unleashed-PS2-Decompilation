/* ASM FALLBACK: non-MW code generation (uses $at, GCC-style); MW C cannot reproduce */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0053C100(void) {
    lw v0, 0x0(a0)
    andi v0, v0, 0x1
    bnel v0, zero, L53C124
    lw a3, 0x8(a0)
    lbu v0, 0x0(a0)
    addiu a3, a0, 0x1
    dsll32 v0, v0, 24
    b L53C128
    dsrl32 v0, v0, 25
L53C124:
    lw v0, 0x4(a0)
L53C128:
    sltu at, a2, v0
    beqz at, L53C170
    nop
    addu a0, a3, v0
    addu a2, a3, a2
    sltu at, a2, a0
    beqz at, L53C170
    nop
    dsll32 v1, a1, 24
    dsra32 v1, v1, 24
    lb v0, 0x0(a2)
L53C154:
    beql v0, v1, L53C164
    addiu a2, a2, 0x1
    b L53C174
    subu v0, a2, a3
L53C164:
    sltu v0, a2, a0
    bnel v0, zero, L53C154
    lb v0, 0x0(a2)
L53C170:
    addiu v0, zero, -0x1
L53C174:
    jr ra
    nop
}
