/* ASM FALLBACK: flag and argument selection branch layout not reproduced in C */
#include "common.h"
extern "C" void func_002ED320(void);
extern "C" void func_0039CC40(void);
extern "C" void func_008D1D70(void);
extern "C" void func_008D22E0(void);
#pragma schedule off
extern "C" asm void CStateDeath_vfunc00_ENM_NIGH(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    sw zero, 0xA88(a1)
    lw v0, 0x10B0(a1)
    bnez v0, L008DB538
    daddu s0, a1, zero
    jal func_0039CC40
    lw a0, 0x594(s0)
    addiu v1, zero, 0xB
    beq v0, v1, L008DB4F8
    daddu a0, zero, zero
    addiu v1, zero, 0xE
    beql v0, v1, L008DB4FC
    addiu a0, zero, 0x1
    addiu v1, zero, 0x28
    beq v0, v1, L008DB4F8
    nop
    b L008DB500
    lbu v0, 0xA12(s0)
L008DB4F8:
    addiu a0, zero, 0x1
L008DB4FC:
    lbu v0, 0xA12(s0)
L008DB500:
    beqz v0, L008DB518
    nop
    beql a0, zero, L008DB524
    addiu a1, zero, 0xD
    b L008DB524
    addiu a1, zero, 0xE
L008DB518:
    beql a0, zero, L008DB524
    addiu a1, zero, 0xD
    addiu a1, zero, 0xE
L008DB524:
    daddu a0, s0, zero
    jal func_008D1D70
    daddu a2, zero, zero
    b L008DB548
    sw zero, 0x4(s1)
L008DB538:
    jal func_002ED320
    nop
    lwc1 f0, 0x68(v0)
    swc1 f0, 0x4(s1)
L008DB548:
    sb zero, 0xA19(s0)
    lui v0, 0x3F80
    sw v0, 0x8(s1)
    daddu a0, s0, zero
    jal func_008D22E0
    addiu a1, zero, 0x1
    sb zero, 0xA1E(s0)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
