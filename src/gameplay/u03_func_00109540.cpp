/* ASM FALLBACK: iterator sign-extension after the walk loop and register choice not reproduced in C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00109540(void) {
    lw v1, 0x130(a0)
    bnez v1, L_00109554
    lw v0, 0x138(a0)
    b L_00109590
    daddu v0, zero, zero
L_00109554:
    sltu v1, a1, v1
    bnel v1, zero, L_00109578
    daddu a0, zero, zero
    b L_00109590
    daddu v0, zero, zero
L_00109568:
    dsll32 v0, v0, 0
    addiu a0, a0, 0x1
    dsra32 v0, v0, 0
    lw v0, 0x4(v0)
L_00109578:
    sltu v1, a0, a1
    bnez v1, L_00109568
    nop 
    dsll32 v0, v0, 0
    dsra32 v0, v0, 0
    lw v0, 0x8(v0)
L_00109590:
    jr ra
    nop 
}
