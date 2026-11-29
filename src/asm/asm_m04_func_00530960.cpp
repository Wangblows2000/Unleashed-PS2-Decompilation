/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0051A4F0(void);
extern "C" void func_0051A7E0(void);
extern "C" void func_0051B010(void);
extern "C" void func_0051C500(void);
#pragma schedule off
extern "C" asm void func_00530960(void) {
    addiu sp, sp, -0x20
    addiu v1, zero, 0x800
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw a2, 0x0(a0)
    beql a2, v1, L00530994
    lh a2, 0xA(a1)
    addiu v1, zero, 0x400
    beql a2, v1, L00530A9C
    ld ra, 0x10(sp)
    b L005309B8
    lw a3, 0x4(a0)
    lh a2, 0xA(a1)
L00530994:
    addiu v1, zero, 0x1
    bne a2, v1, L00530A98
    lw a3, 0x4(a0)
    sll v1, a2, 3
    subu v1, v1, a2
    sll v1, v1, 4
    addu v1, a3, v1
    addiu s0, v1, 0x1C
    lw a3, 0x4(a0)
L005309B8:
    addiu v1, zero, 0x20
    lw a2, 0x40(a3)
    lui a0, 0x4000
    or a0, a2, a0
    sw a0, 0x40(a3)
    lw a0, 0x24(a1)
    lw a2, 0x1C(a1)
    lw a1, 0x4(a1)
    andi a1, a1, 0xE77
    beql a1, v1, L00530A5C
    daddu a1, a2, zero
    addiu v1, zero, 0x10
    beql a1, v1, L00530A48
    daddu a1, a2, zero
    addiu v1, zero, 0x4
    beql a1, v1, L00530A34
    daddu a1, a2, zero
    addiu v1, zero, 0x2
    beql a1, v1, L00530A20
    daddu a1, a2, zero
    addiu v1, zero, 0x1
    beql a1, v1, L00530A68
    lwc1 $f0, 0x0(s0)
    b L00530A64
    nop
    daddu a1, a2, zero
L00530A20:
    jal func_0051A7E0
    daddu a2, s0, zero
    b L00530A64
    nop
    daddu a1, a2, zero
L00530A34:
    jal func_0051A4F0
    daddu a2, s0, zero
    b L00530A64
    nop
    daddu a1, a2, zero
L00530A48:
    jal func_0051B010
    daddu a2, s0, zero
    b L00530A64
    nop
    daddu a1, a2, zero
L00530A5C:
    jal func_0051C500
    daddu a2, s0, zero
L00530A64:
    lwc1 $f0, 0x0(s0)
L00530A68:
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L00530A88
    lui v1, 0x4300
    b L00530A90
    lwc1 $f0, 0x0(s0)
    lui v1, 0x4300
L00530A88:
    mtc1 v1, $f1
    lwc1 $f0, 0x0(s0)
L00530A90:
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x0(s0)
L00530A98:
    ld ra, 0x10(sp)
L00530A9C:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

