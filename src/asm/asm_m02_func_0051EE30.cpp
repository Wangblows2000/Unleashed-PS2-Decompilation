/* ASM FALLBACK: C attempts did not reproduce the original (library code with 8-byte branch-target nop padding) */
#include "common.h"
extern "C" void func_00524ED0(void);
extern "C" void func_00525210(void);
extern "C" void func_00535350(void);
#pragma schedule off
extern "C" asm void func_0051EE30(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x42A8(gp)
    bnez v0, L0051EE50
    daddu s0, a0, zero
    b L0051EEC8
    addiu v0, zero, -0x1
L0051EE50:
    lw v1, 0x4(v0)
    bnel v1, zero, L0051EE64
    sll v0, a1, 2
    b L0051EEC8
    addiu v0, zero, -0x1
L0051EE64:
    addu v0, v0, a1
    sll v0, v0, 4
    addu v0, v1, v0
    jal func_00525210
    sw v0, 0x2C(sp)
    beqz v0, L0051EEB8
    nop
    addiu a0, sp, 0x2C
    jal func_00524ED0
    addiu a1, zero, 0x1
    slti at, v0, -0x1
    beqz at, L0051EEB8
    nop
L0051EE98:
    nop
    nop
    nop
    nop
    nop
    b L0051EE98
    nop
    nop
L0051EEB8:
    lw a0, 0x2C(sp)
    jal func_00535350
    daddu a1, s0, zero
    addiu v0, zero, 0x1
L0051EEC8:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

