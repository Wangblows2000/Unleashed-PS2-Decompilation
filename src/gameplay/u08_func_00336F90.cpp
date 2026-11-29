/* ASM FALLBACK: same bool helper materialisation as func_00336560 (xori/sltiu then re-select) not reproduced by C */
#include "common.h"
extern "C" u8 D_00871A88;
extern "C" s32 D_00872F48;
extern "C" void func_00331570();
extern "C" void func_00336970();
#pragma schedule off
extern "C" asm void func_00336F90(void) {
    addiu sp, sp, -0x10
    lbu v1, D_00871A88
    beqz v1, L_00336FC0
    sd ra, 0x0(sp)
    lw v1, D_00872F48
    lw v1, 0x38(v1)
    xori v1, v1, 0x1
    sltiu v1, v1, 0x1
    beql v1, zero, L_00336FC4
    daddu v1, zero, zero
    b L_00336FC4
    daddiu v1, zero, 0x1
L_00336FC0:
    daddiu v1, zero, 0x1
L_00336FC4:
    beqz v1, L_00337000
    nop
    lbu v1, 0x88(a0)
    andi v1, v1, 0x3
    beql v1, zero, L_00336FEC
    lw v1, 0x80(a0)
    jal func_00331570
    nop
    b L_0033700C
    ld ra, 0x0(sp)
L_00336FEC:
    bltz v1, L_00337008
    addiu a1, a0, 0x80
    addiu v1, v1, 0x1
    b L_00337008
    sw v1, 0x0(a1)
L_00337000:
    jal func_00336970
    nop
L_00337008:
    ld ra, 0x0(sp)
L_0033700C:
    jr ra
    addiu sp, sp, 0x10
}
