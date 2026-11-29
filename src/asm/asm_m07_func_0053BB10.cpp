/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_000DCD20(void);
extern "C" void func_00312320(void);
extern "C" void func_003123A0(void);
extern "C" void func_0067A960(void);
extern "C" void func_0067A9A8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0053BB10(void) {
    addiu sp, sp, -0x80
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    sw zero, 0x0(a0)
    daddu s0, a0, zero
    sw zero, 0x4(a0)
    sw zero, 0x8(a0)
    sh zero, 0xC(a0)
    sh zero, 0xE(a0)
    jal func_0067A960
    daddu a0, s1, zero
    beql v0, zero, L0053BB5C
    daddu a0, s1, zero
    addiu v1, zero, 0x2
    daddu v0, s0, zero
    b L0053BD74
    sh v1, 0xE(s0)
L0053BB5C:
    jal func_0067A9A8
    nop
    beqz v0, L0053BB7C
    nop
    addiu v1, zero, 0x1
    daddu v0, s0, zero
    b L0053BD74
    sh v1, 0xE(s0)
L0053BB7C:
    lui a1, 0x82
    daddu a3, s1, zero
    addiu a0, sp, 0x30
    addiu a1, a1, -0x7FB0
    jal func_00681230
    addiu a2, zero, 0x1F
    daddu a0, s0, zero
    jal func_000DCD20
    addiu a1, sp, 0x30
    lw v0, 0x0(s0)
    andi v0, v0, 0x1
    beql v0, zero, L0053BBB4
    addiu v0, s0, 0x1
    lw v0, 0x8(s0)
L0053BBB4:
    addiu a2, v0, 0x23
    b L0053BC00
    addiu a0, s0, 0x1
L0053BBC0:
    dsll32 v1, a2, 0
    dsra32 v1, v1, 0
    addiu a2, v1, 0x1
    sll v0, a1, 2
    addu v0, v0, a1
    sll v0, v0, 1
    sh v0, 0xC(s0)
    lb v1, 0x0(v1)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v1, v1, -0x30
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    addu v0, v0, v1
    sh v0, 0xC(s0)
    nop
L0053BC00:
    lw v0, 0x0(s0)
    andi a1, v0, 0x1
    bnez a1, L0053BC28
    nop
    lbu v0, 0x0(s0)
    daddu v1, a0, zero
    dsll32 v0, v0, 24
    b L0053BC30
    dsrl32 v0, v0, 25
    nop
L0053BC28:
    lw v1, 0x8(s0)
    lw v0, 0x4(s0)
L0053BC30:
    addu v1, v1, v0
    dsll32 v0, a2, 0
    dsra32 v0, v0, 0
    xor v0, v0, v1
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    bnel v0, zero, L0053BBC0
    lh a1, 0xC(s0)
    beql a1, zero, L0053BC5C
    addiu v0, s0, 0x1
    lw v0, 0x8(s0)
L0053BC5C:
    lb v1, 0x22(v0)
    addiu a0, v0, 0x22
    addiu v0, zero, 0x2D
    bnel v1, v0, L0053BC80
    lw v1, 0x0(s0)
    lh v0, 0xC(s0)
    negu v0, v0
    sh v0, 0xC(s0)
    lw v1, 0x0(s0)
L0053BC80:
    dsll32 v0, a0, 0
    dsra32 v0, v0, 0
    andi v1, v1, 0x1
    bnez v1, L0053BCA8
    addiu v0, v0, -0x1
    lbu v1, 0x0(s0)
    addiu a0, s0, 0x1
    dsll32 v1, v1, 24
    b L0053BCB0
    dsrl32 v1, v1, 25
L0053BCA8:
    lw a0, 0x8(s0)
    lw v1, 0x4(s0)
L0053BCB0:
    addu a3, a0, v1
    dsll32 a2, v0, 0
    dsra32 a2, a2, 0
    addiu a0, sp, 0x78
    jal func_00312320
    daddu a1, s0, zero
    lw v0, 0x0(s0)
    andi v0, v0, 0x1
    beql v0, zero, L0053BCDC
    addiu v0, s0, 0x1
    lw v0, 0x8(s0)
L0053BCDC:
    addiu a2, v0, 0x1
    addiu a0, sp, 0x70
    jal func_003123A0
    daddu a1, s0, zero
    lw v0, 0x0(s0)
    andi v0, v0, 0x1
    beql v0, zero, L0053BD00
    addiu a1, s0, 0x1
    lw a1, 0x8(s0)
L0053BD00:
    b L0053BD20
    addiu a0, s0, 0x1
L0053BD08:
    dsra32 v1, v1, 0
    lb v0, 0x0(v1)
    addiu a1, v1, 0x1
    addiu v0, v0, -0x30
    sb v0, 0x0(v1)
    nop
L0053BD20:
    lw v0, 0x0(s0)
    andi v0, v0, 0x1
    bnez v0, L0053BD48
    nop
    lbu v0, 0x0(s0)
    daddu v1, a0, zero
    dsll32 v0, v0, 24
    b L0053BD50
    dsrl32 v0, v0, 25
    nop
L0053BD48:
    lw v1, 0x8(s0)
    lw v0, 0x4(s0)
L0053BD50:
    addu v1, v1, v0
    dsll32 v0, a1, 0
    dsra32 v0, v0, 0
    xor v0, v0, v1
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    bnel v0, zero, L0053BD08
    dsll32 v1, a1, 0
    daddu v0, s0, zero
L0053BD74:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

