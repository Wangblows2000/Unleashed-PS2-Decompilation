/* ASM FALLBACK: iterator temporaries: size reload and unfolded 0+n index not reproduced by C variants */
#include "common.h"
extern "C" void func_002D37F0();
extern "C" void func_002D4790();
#pragma schedule off
extern "C" asm void func_002D2AF0(void) {
    addiu sp, sp, -0x40
    sd ra, 0x0(sp)
    sb a2, 0x1F(sp)
    lw v1, 0x4(a0)
    sltu at, v1, a1
    beqz at, L_002D2B30
    daddu a3, a0, zero
    lw v0, 0x4(a3)
    subu a2, a1, v1
    sw a3, 0x38(sp)
    sw v0, 0x3C(sp)
    ld a1, 0x38(sp)
    jal func_002D4790
    addiu a3, sp, 0x1F
    b L_002D2B70
    ld ra, 0x0(sp)
L_002D2B30:
    sltu at, a1, v1
    beqz at, L_002D2B6C
    nop
    daddu v0, zero, zero
    sw a3, 0x20(sp)
    addu v0, v0, a1
    sw a3, 0x28(sp)
    sw v0, 0x2C(sp)
    daddu a1, a3, zero
    lw v0, 0x4(a3)
    ld a2, 0x28(sp)
    sw v0, 0x24(sp)
    ld a3, 0x20(sp)
    jal func_002D37F0
    addiu a0, sp, 0x30
L_002D2B6C:
    ld ra, 0x0(sp)
L_002D2B70:
    jr ra
    addiu sp, sp, 0x40
}
