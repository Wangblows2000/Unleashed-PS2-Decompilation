/* ASM FALLBACK: tag argument read through a computed stack pointer after the size select is not reproduced in C */
#include "common.h"
extern "C" void BasicString_ReplaceRange(void);
#pragma schedule off
extern "C" asm void func_003122C0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x0(sp)
    lw v1, 0x0(a0)
    andi v1, v1, 0x1
    beqz v1, L_003122E0
    daddu v0, a2, zero
    b L_003122EC
    lw a2, 0x4(a0)
L_003122E0:
    lbu v1, 0x0(a0)
    dsll32 v1, v1, 24
    dsrl32 a2, v1, 25
L_003122EC:
    dsll32 t0, v0, 0
    dsll32 a3, a1, 0
    addiu v0, sp, 0x1C
    dsra32 a3, a3, 0
    lb t1, 0x0(v0)
    dsra32 t0, t0, 0
    jal BasicString_ReplaceRange
    daddu a1, zero, zero
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
