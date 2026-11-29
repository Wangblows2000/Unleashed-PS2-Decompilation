/* ASM FALLBACK: C attempts did not reproduce the original (switch join with retained dead delay-slot duplicates) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00159710(void) {
    addiu v0, zero, 0x2
    beq a2, v0, L00159760
    nop
    addiu v0, zero, 0x1
    beql a2, v0, L0015974C
    lw v0, 0x4(a0)
    beql a2, zero, L0015973C
    lw v0, 0x8(a0)
    b L00159758
    addiu v0, zero, -0x1
    lw v0, 0x8(a0)
L0015973C:
    addu a1, v0, a1
    b L00159760
    sw a1, 0x8(a0)
    lw v0, 0x4(a0)
L0015974C:
    b L00159760
    subu a1, v0, a1
    addiu v0, zero, -0x1
L00159758:
    b L0015978C
    nop
L00159760:
    bltzl a1, L0015978C
    addiu v0, zero, -0x1
    lw v0, 0x4(a0)
    slt at, v0, a1
    beql at, zero, L00159788
    sw a1, 0x8(a0)
    addiu v0, zero, -0x1
    b L0015978C
    nop
    sw a1, 0x8(a0)
L00159788:
    daddu v0, a1, zero
L0015978C:
    jr ra
    nop
}
#pragma schedule on

