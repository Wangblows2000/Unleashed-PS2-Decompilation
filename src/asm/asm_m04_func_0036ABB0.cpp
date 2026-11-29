/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010CF30(void);
extern "C" void func_0036A6C0(void);
extern "C" void func_0036A800(void);
#pragma schedule off
extern "C" asm void func_0036ABB0(void) {
    addiu sp, sp, -0x20
    lui v0, 0x88
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_0010CF30
    lhu a0, -0x7C8(v0)
    andi v1, v0, 0xFFFF
    addiu v0, zero, 0x6A
    beql v1, v0, L0036AD00
    addiu v0, zero, 0x6D
    addiu v0, zero, 0x69
    beq v1, v0, L0036AC4C
    nop
    addiu v0, zero, 0x68
    beq v1, v0, L0036AC4C
    nop
    addiu v0, zero, 0x67
    beq v1, v0, L0036AC4C
    nop
    addiu v0, zero, 0x66
    beq v1, v0, L0036AC4C
    nop
    addiu v0, zero, 0x65
    beq v1, v0, L0036AC4C
    nop
    addiu v0, zero, 0x7
    beql v1, v0, L0036AC30
    daddu a0, s0, zero
    b L0036AC58
    nop
    daddu a0, s0, zero
L0036AC30:
    daddu a1, zero, zero
    jal func_0036A6C0
    addiu a2, zero, 0x1
    bnez v0, L0036AC58
    nop
    b L0036AD00
    addiu v0, zero, 0x6D
L0036AC4C:
    addiu v0, zero, 0x6D
    b L0036AD00
    nop
L0036AC58:
    lui v1, 0x88
    lui v0, 0x88
    lw v1, -0x84C(v1)
    sltiu at, v1, 0x7
    beqz at, L0036ACC4
    lw a0, -0x83C(v0)
    sll v0, v1, 2
    lui v1, 0x7F
    addiu v1, v1, -0x46A0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    b L0036ACC8
    daddu a1, zero, zero
    b L0036ACC8
    addiu a1, zero, 0x2
    b L0036ACC8
    addiu a1, zero, 0x3
    b L0036ACC8
    addiu a1, zero, 0x4
    b L0036ACC8
    addiu a1, zero, 0x5
    b L0036ACC8
    addiu a1, zero, 0x6
    b L0036ACC8
    addiu a1, zero, 0x7
L0036ACC4:
    daddu a1, zero, zero
L0036ACC8:
    addiu a2, zero, 0x1
    beql a0, a2, L0036ACF8
    daddu a0, s0, zero
    beql a0, zero, L0036ACF4
    daddu a2, zero, zero
    b L0036ACF4
    daddu a2, zero, zero
    daddu a2, zero, zero
    b L0036ACF4
    nop
    daddu a2, zero, zero
L0036ACF4:
    daddu a0, s0, zero
L0036ACF8:
    jal func_0036A800
    addiu a3, zero, 0x1
L0036AD00:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

