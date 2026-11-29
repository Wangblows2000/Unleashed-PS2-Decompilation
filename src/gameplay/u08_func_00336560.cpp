/* ASM FALLBACK: bool helper value materialisation (xori/sltiu then beql re-select) not reproduced by C variants */
#include "common.h"
extern "C" u8 D_00871A88;
extern "C" s32 D_00872F48;
extern "C" void func_00331B20();
#pragma schedule off
extern "C" asm void func_00336560(void) {
    addiu sp, sp, -0x20
    lbu v0, D_00871A88
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v0, L_00336598
    daddu s0, a0, zero
    lw v0, D_00872F48
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L_0033659C
    daddu v0, zero, zero
    b L_0033659C
    daddiu v0, zero, 0x1
L_00336598:
    daddiu v0, zero, 0x1
L_0033659C:
    beql v0, zero, L_003365B8
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_00331B20
    addiu a1, zero, 0x3
    b L_003365C4
    lw v1, 0x80(s0)
L_003365B8:
    jal func_00331B20
    daddu a1, zero, zero
    lw v1, 0x80(s0)
L_003365C4:
    bltz v1, L_003365D4
    addiu a0, s0, 0x80
    addiu v1, v1, 0x1
    sw v1, 0x0(a0)
L_003365D4:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
