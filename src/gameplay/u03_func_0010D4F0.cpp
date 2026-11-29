/* ASM FALLBACK: C version matches except a key/table register swap */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0010D4F0(void) {
    lw a2, 0xD0(a0)
    andi a3, a1, 0xFFFF
    lw a1, 0x10(a2)
    b L_0010D530
    daddu t0, zero, zero
L_0010D504:
    lw v0, 0xC(a2)
    subu v1, v1, t0
    sll v1, v1, 2
    addu v0, v0, v1
    lhu v0, 0x0(v0)
    bnel a3, v0, L_0010D530
    addiu t0, t0, 0x1
    lw v0, 0xD0(a0)
    lw v0, 0xC(v0)
    b L_0010D540
    addu v0, v0, v1
L_0010D530:
    sltu v0, t0, a1
    bnel v0, zero, L_0010D504
    sll v1, t0, 4
    daddu v0, zero, zero
L_0010D540:
    jr ra
    nop 
}
