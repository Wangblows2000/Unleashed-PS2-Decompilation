/* ASM FALLBACK: C attempts did not reproduce the original (library code with 8-byte branch-target nop padding) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00539180(void) {
    lhu t0, 0x2(a0)
    addiu v1, zero, 0x5000
    addiu a3, zero, -0x1
    bne t0, v1, L00539198
    daddu a2, zero, zero
    addiu a0, a0, 0x20
L00539198:
    srl v1, a1, 8
    addiu t6, zero, 0x1000
    addiu t4, zero, 0x1
    addiu t7, zero, 0x3000
    addiu t1, zero, -0x4000
    b L00539220
    addiu a1, zero, 0x6000
L005391B4:
    beq t0, t7, L00539218
    addiu t2, t2, 0x1
    beq t0, t6, L005391D0
    nop
    b L00539220
    nop
    nop
L005391D0:
    bnez a2, L005391E8
    addiu t5, a0, 0x20
    lhu a3, 0x4(t5)
    daddu a2, t4, zero
    andi a3, a3, 0x3FFF
    subu a3, v1, a3
L005391E8:
    sll t0, t2, 4
    addu a0, a0, t0
    andi t3, a3, 0xFFFF
    lhu t0, 0x4(t5)
    andi t2, t0, 0x3FFF
    addu t2, t2, t3
    and t0, t0, t1
    andi t2, t2, 0x3FFF
    or t0, t0, t2
    b L00539220
    sh t0, 0x4(t5)
    nop
L00539218:
    addiu a0, a0, 0x10
    nop
L00539220:
    lhu t0, 0x2(a0)
    bnel t0, a1, L005391B4
    lhu t2, 0x0(a0)
    jr ra
    nop
}
#pragma schedule on

