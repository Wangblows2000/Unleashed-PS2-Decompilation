/* ASM FALLBACK: C attempts did not reproduce the original (loop-invariant hoisting and frame size) */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_00218A70(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036CE50(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0046EA90(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, zero, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, zero, zero
L0046EAB0:
    bnel s0, zero, L0046EADC
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a3, s2, 0x41
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3398
    jal func_00681230
    addiu a2, a2, -0x3388
    b L0046EAF8
    addiu s0, s0, 0x1
L0046EADC:
    lui a2, 0x80
    addiu a3, s2, 0x41
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3398
    jal func_00681230
    addiu a2, a2, -0x3380
    addiu s0, s0, 0x1
L0046EAF8:
    sltiu v0, s0, 0x2
    bnez v0, L0046EAB0
    nop
    lui a2, 0x80
    addiu a0, s1, 0x24C
    addiu a1, sp, 0x60
    addiu a2, a2, -0x3098
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x80
    addiu a0, s1, 0x24C
    addiu a1, sp, 0x60
    addiu a2, a2, -0x3088
    jal func_00218A70
    daddu a3, zero, zero
    addiu s2, s2, 0x1
    sltiu v1, s2, 0x6
    bnel v1, zero, L0046EAB0
    daddu s0, zero, zero
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f2, 0x6228(v1)
    daddu s0, zero, zero
    lwc1 $f1, 0x622C(a0)
    lui v1, 0x76
    lwc1 $f0, 0x6230(v1)
    swc1 $f2, 0xA0(sp)
    swc1 $f1, 0xA4(sp)
    b L0046EBA0
    swc1 $f0, 0xA8(sp)
L0046EB70:
    addiu a0, s1, 0x24C
    daddu a1, s2, zero
    addiu a2, a2, -0x3098
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x80
    daddu a1, s2, zero
    addiu a0, s1, 0x24C
    addiu a2, a2, -0x3088
    jal func_00218A70
    daddu a3, zero, zero
    addiu s0, s0, 0x1
L0046EBA0:
    sll v1, s0, 2
    addu v1, v1, sp
    addiu v1, v1, 0xA0
    lw s2, 0x0(v1)
    bnel s2, zero, L0046EB70
    lui a2, 0x80
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f2, 0x6238(v1)
    daddu s0, zero, zero
    lwc1 $f1, 0x623C(a0)
    lui v1, 0x76
    lwc1 $f0, 0x6240(v1)
    swc1 $f2, 0x90(sp)
    swc1 $f1, 0x94(sp)
    b L0046EC14
    swc1 $f0, 0x98(sp)
L0046EBE4:
    addiu a0, s1, 0x24C
    daddu a1, s2, zero
    addiu a2, a2, -0x3098
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x80
    daddu a1, s2, zero
    addiu a0, s1, 0x24C
    addiu a2, a2, -0x3088
    jal func_00218A70
    daddu a3, zero, zero
    addiu s0, s0, 0x1
L0046EC14:
    sll v1, s0, 2
    addu v1, v1, sp
    addiu v1, v1, 0x90
    lw s2, 0x0(v1)
    bnel s2, zero, L0046EBE4
    lui a2, 0x80
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f2, 0x6248(v1)
    daddu s0, zero, zero
    lwc1 $f1, 0x624C(a0)
    lui v1, 0x76
    lwc1 $f0, 0x6250(v1)
    swc1 $f2, 0x80(sp)
    swc1 $f1, 0x84(sp)
    b L0046EC88
    swc1 $f0, 0x88(sp)
L0046EC58:
    addiu a0, s1, 0x24C
    daddu a1, s2, zero
    addiu a2, a2, -0x3098
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x80
    daddu a1, s2, zero
    addiu a0, s1, 0x24C
    addiu a2, a2, -0x3088
    jal func_00218A70
    daddu a3, zero, zero
    addiu s0, s0, 0x1
L0046EC88:
    sll v1, s0, 2
    addu v1, v1, sp
    addiu v1, v1, 0x80
    lw s2, 0x0(v1)
    bnel s2, zero, L0046EC58
    lui a2, 0x80
    lui a3, 0x76
    addiu a2, sp, 0x40
    addiu a3, a3, 0x6260
    addiu a1, zero, 0x3
L0046ECB0:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    sw v1, 0x4(a2)
    addiu a3, a3, 0x8
    bgtz a1, L0046ECB0
    addiu a2, a2, 0x8
    lw v1, -0x5368(gp)
    bnel v1, zero, L0046ED28
    lw v1, -0x5368(gp)
    lb v1, -0x536C(gp)
    bnez v1, L0046ED18
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0x7EE8
    addiu v1, zero, 0x1
    sb v1, -0x536C(gp)
L0046ED18:
    lui v1, 0x87
    addiu v1, v1, 0x4500
    sw v1, -0x5368(gp)
    lw v1, -0x5368(gp)
L0046ED28:
    lw v1, 0x28(v1)
    xori v1, v1, 0x6
    sltiu v1, v1, 0x1
    beql v1, zero, L0046ED5C
    lbu v1, 0x70(s1)
    jal func_00364F90
    nop
    jal func_0036CE50
    daddu a0, v0, zero
    bnel v0, zero, L0046ED68
    daddiu v1, zero, 0x1
    b L0046ED68
    daddu v1, zero, zero
L0046ED5C:
    beql v1, zero, L0046ED68
    daddu v1, zero, zero
    daddiu v1, zero, 0x1
L0046ED68:
    andi s0, v1, 0xFF
    b L0046ED88
    daddu s2, zero, zero
L0046ED74:
    addiu a0, s1, 0x24C
    addiu a1, a1, -0x3370
    jal func_00218A70
    daddu a3, s0, zero
    addiu s2, s2, 0x1
L0046ED88:
    sll v1, s2, 2
    addu v1, v1, sp
    lw a2, 0x40(v1)
    bnel a2, zero, L0046ED74
    lui a1, 0x80
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

