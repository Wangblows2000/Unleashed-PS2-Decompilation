/* ASM FALLBACK: C attempts on identical shape 0x002CEBA0 did not reproduce the original */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_003106B0(void);
#pragma schedule off
extern "C" asm void func_003105B0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw a1, 0x20(a0)
    lw a0, 0x1C(a0)
    slt v1, a0, a1
    bnel v1, zero, L0031067C
    daddu s0, zero, zero
    lbu v1, 0x34(s2)
    andi v1, v1, 0x4
    beql v1, zero, L00310690
    ld ra, 0x30(sp)
    lui v0, 0x85
    sw a0, 0x44(sp)
    addiu v0, v0, 0x2F40
    addiu a0, sp, 0x40
    sw v0, 0x40(sp)
    jal func_000D15C0
    sw a1, 0x48(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5960
    sw v1, 0x40(sp)
    daddu s0, zero, zero
    b L0031067C
    nop
    dsll32 a1, s0, 0
L00310628:
    lw a2, 0x8(s2)
    dsra32 a1, a1, 0
    lw a0, 0x1C(s2)
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 4
    addu a1, a2, v1
    lw v1, 0x0(a1)
    bnel a0, v1, L0031067C
    daddiu s0, s0, 0x1
    lbu v0, 0x5C(s2)
    beql v0, zero, L00310668
    daddu t0, zero, zero
    b L00310668
    addiu t0, s2, 0x60
    daddu t0, zero, zero
L00310668:
    daddu a0, s1, zero
    addiu a2, a1, 0x4
    jal func_003106B0
    addiu a3, s2, 0x38
    daddiu s0, s0, 0x1
L0031067C:
    lwu v1, 0x4(s2)
    sltu v1, s0, v1
    bnel v1, zero, L00310628
    dsll32 a1, s0, 0
    ld ra, 0x30(sp)
L00310690:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

