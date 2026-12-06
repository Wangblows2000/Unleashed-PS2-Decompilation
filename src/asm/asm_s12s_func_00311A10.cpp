/* ASM FALLBACK: 1 C attempt did not reproduce the original (inlined string search/strip loops) */
#include "common.h"
extern "C" void BasicString_ReplaceRange(void);
extern "C" void func_002CE8A0(void);
extern "C" void func_003115B0(void);
extern "C" void func_00312120(void);
extern "C" void func_00312320(void);
extern "C" void func_003123A0(void);
#pragma schedule off
extern "C" asm void func_00311A10(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lh v1, 0x38(a0)
    ld v0, 0x30(a0)
    ld s2, 0x28(a0)
    sw s4, 0x60(sp)
    sh v1, 0x64(sp)
    sd v0, 0x68(sp)
    bnez s2, L00311A58
    sd s2, 0x70(sp)
    addiu s2, zero, 0x1
L00311A58:
    daddiu v0, s2, -0x1
    daddu a0, s4, zero
    sd v0, 0x28(s4)
    jal func_003115B0
    daddu a2, s3, zero
    daddu s1, v0, zero
    slti v1, s1, -0x4
    bnel v1, zero, L00311D60
    lh a3, 0x38(s4)
    dsll32 s0, s1, 0
    dsra32 s0, s0, 0
    slt at, s0, s2
    beqz at, L00311D5C
    nop
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L00311AA4
    addiu v0, s3, 0x1
    lw v0, 0x8(s3)
L00311AA4:
    lb v1, 0x1(v0)
    addiu v0, zero, 0x2E
    bnel v1, v0, L00311AE0
    lb t1, 0x84(sp)
    daddiu v0, s2, 0x1
    lb t1, 0x88(sp)
    dsll32 a1, v0, 0
    daddu a0, s3, zero
    dsra32 a1, a1, 0
    addiu a2, zero, -0x1
    daddu a3, zero, zero
    jal BasicString_ReplaceRange
    daddu t0, zero, zero
    b L00311AF8
    nop
L00311AE0:
    daddu a0, s3, zero
    addiu a1, zero, 0x1
    addiu a2, zero, -0x1
    daddu a3, zero, zero
    jal BasicString_ReplaceRange
    daddu t0, zero, zero
L00311AF8:
    bgez s1, L00311B84
    nop
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    andi a0, v0, 0xFF
    beql a0, zero, L00311B20
    lw v0, 0x8(s3)
    addiu v0, s3, 0x1
L00311B20:
    lb v1, 0x1(v0)
    addiu v0, zero, 0x2E
    bnel v1, v0, L00311B50
    negu a3, s1
    beql a0, zero, L00311B3C
    lw v0, 0x8(s3)
    addiu v0, s3, 0x1
L00311B3C:
    addiu a2, v0, 0x1
    addiu a0, sp, 0xAC
    jal func_003123A0
    daddu a1, s3, zero
    negu a3, s1
L00311B50:
    daddu a0, s3, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu t0, zero, 0x30
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    daddu a2, zero, zero
    daddu a3, a1, zero
    jal func_002CE8A0
    addiu t0, zero, 0x2E
    b L00311BF0
    lhu v1, 0x38(s4)
L00311B84:
    blez s1, L00311BEC
    nop
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L00311BA0
    addiu v0, s3, 0x1
    lw v0, 0x8(s3)
L00311BA0:
    addiu a2, v0, 0x1
    addiu a0, sp, 0xA4
    jal func_003123A0
    daddu a1, s3, zero
    daddiu v1, s2, -0x1
    slt v1, s0, v1
    bnel v1, zero, L00311BD8
    addiu a1, s1, 0x1
    lhu v1, 0x38(s4)
    andi v1, v1, 0x400
    andi v1, v1, 0xFFFF
    beqz v1, L00311BEC
    nop
    addiu a1, s1, 0x1
L00311BD8:
    daddu a0, s3, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x1
    jal func_002CE8A0
    addiu t0, zero, 0x2E
L00311BEC:
    lhu v1, 0x38(s4)
L00311BF0:
    andi v1, v1, 0x400
    andi v1, v1, 0xFFFF
    bnel v1, zero, L00311D40
    lh a2, 0x64(sp)
    lw v1, 0x0(s3)
    andi a2, v1, 0x1
    bnel a2, zero, L00311C24
    lw t0, 0x8(s3)
    lbu v1, 0x0(s3)
    addiu t0, s3, 0x1
    dsll32 v1, v1, 24
    b L00311C28
    dsrl32 v1, v1, 25
L00311C24:
    lw v1, 0x4(s3)
L00311C28:
    beql v1, zero, L00311C60
    addiu a0, zero, -0x1
    addu a1, t0, v1
    daddu a3, t0, zero
    b L00311C50
    addiu a0, zero, 0x2E
L00311C40:
    bnel v1, a0, L00311C50
    addiu a3, a3, 0x1
    b L00311C60
    subu a0, a3, t0
L00311C50:
    sltu v1, a3, a1
    bnel v1, zero, L00311C40
    lb v1, 0x0(a3)
    addiu a0, zero, -0x1
L00311C60:
    addiu v1, zero, -0x1
    beq a0, v1, L00311D3C
    nop
    bnel a2, zero, L00311C88
    lw a0, 0x8(s3)
    lbu v1, 0x0(s3)
    addiu a0, s3, 0x1
    dsll32 v1, v1, 24
    b L00311C8C
    dsrl32 v1, v1, 25
L00311C88:
    lw v1, 0x4(s3)
L00311C8C:
    addu a3, a0, v1
    addiu a0, zero, 0x30
    b L00311CA4
    addiu v1, a3, -0x1
L00311C9C:
    dsra32 v1, v1, 0
    addiu v1, v1, -0x1
L00311CA4:
    dsll32 a2, v1, 0
    dsra32 a2, a2, 0
    lb a1, 0x0(a2)
    beql a1, a0, L00311C9C
    dsll32 v1, v1, 0
    dsll32 a3, a3, 0
    addiu a2, a2, 0x1
    dsra32 a3, a3, 0
    xor v1, a2, a3
    sltiu v1, v1, 0x1
    xori v1, v1, 0x1
    beql v1, zero, L00311CE8
    lw v1, 0x0(s3)
    addiu a0, sp, 0x9C
    jal func_00312320
    daddu a1, s3, zero
    lw v1, 0x0(s3)
L00311CE8:
    andi v1, v1, 0x1
    sltu v1, zero, v1
    xori v1, v1, 0x1
    andi a1, v1, 0xFF
    beql a1, zero, L00311D0C
    lw v1, 0x4(s3)
    lbu v1, 0x0(s3)
    dsll32 v1, v1, 24
    dsrl32 v1, v1, 25
L00311D0C:
    beqz a1, L00311D1C
    addiu a0, v1, -0x1
    b L00311D20
    addiu v1, s3, 0x1
L00311D1C:
    lw v1, 0x8(s3)
L00311D20:
    addu a0, v1, a0
    lb a0, 0x0(a0)
    addiu v1, zero, 0x2E
    bne a0, v1, L00311D3C
    nop
    jal func_00312120
    daddu a0, s3, zero
L00311D3C:
    lh a2, 0x64(sp)
L00311D40:
    lw a1, 0x60(sp)
    ld a0, 0x68(sp)
    ld v1, 0x70(sp)
    sh a2, 0x38(a1)
    sd a0, 0x30(a1)
    b L00311EE8
    sd v1, 0x28(a1)
L00311D5C:
    lh a3, 0x38(s4)
L00311D60:
    andi v1, a3, 0xFFFF
    andi v1, v1, 0x400
    andi v1, v1, 0xFFFF
    bnel v1, zero, L00311ED0
    lh a2, 0x64(sp)
    lw v1, 0x0(s3)
    andi a1, v1, 0x1
    sltu v1, zero, a1
    xori v1, v1, 0x1
    andi a2, v1, 0xFF
    beql a2, zero, L00311D94
    lw v1, 0x8(s3)
    addiu v1, s3, 0x1
L00311D94:
    lb a0, 0x1(v1)
    addiu v1, zero, 0x2E
    bne a0, v1, L00311ECC
    nop
    andi v1, a3, 0xFFFF
    andi v1, v1, 0x4000
    andi v1, v1, 0xFFFF
    beql v1, zero, L00311DBC
    addiu v1, zero, 0x65
    addiu v1, zero, 0x45
L00311DBC:
    dsll32 s0, v1, 24
    bnez a1, L00311DDC
    dsra32 s0, s0, 24
    lbu v1, 0x0(s3)
    addiu t0, s3, 0x1
    dsll32 v1, v1, 24
    b L00311DE4
    dsrl32 v1, v1, 25
L00311DDC:
    lw t0, 0x8(s3)
    lw v1, 0x4(s3)
L00311DE4:
    beql v1, zero, L00311E20
    addiu a0, zero, -0x1
    dsll32 a0, s0, 24
    addu a1, t0, v1
    daddu a3, t0, zero
    b L00311E10
    dsra32 a0, a0, 24
L00311E00:
    bnel a0, v1, L00311E10
    addiu a3, a3, 0x1
    b L00311E20
    subu a0, a3, t0
L00311E10:
    sltu v1, a3, a1
    bnel v1, zero, L00311E00
    lb v1, 0x0(a3)
    addiu a0, zero, -0x1
L00311E20:
    beql a2, zero, L00311E2C
    lw v1, 0x8(s3)
    addiu v1, s3, 0x1
L00311E2C:
    addu a3, v1, a0
    addiu a0, zero, 0x30
    b L00311E44
    addiu v1, a3, -0x1
L00311E3C:
    dsra32 v1, v1, 0
    addiu v1, v1, -0x1
L00311E44:
    dsll32 a2, v1, 0
    dsra32 a2, a2, 0
    lb a1, 0x0(a2)
    beql a1, a0, L00311E3C
    dsll32 v1, v1, 0
    dsll32 a3, a3, 0
    addiu a2, a2, 0x1
    dsra32 a3, a3, 0
    xor v1, a2, a3
    sltiu v1, v1, 0x1
    xori v1, v1, 0x1
    beql v1, zero, L00311E88
    lw v1, 0x0(s3)
    addiu a0, sp, 0x98
    jal func_00312320
    daddu a1, s3, zero
    lw v1, 0x0(s3)
L00311E88:
    dsll32 a0, s0, 24
    andi v1, v1, 0x1
    beqz v1, L00311EA0
    dsra32 a0, a0, 24
    b L00311EA4
    lw v1, 0x8(s3)
L00311EA0:
    addiu v1, s3, 0x1
L00311EA4:
    lb v1, 0x2(v1)
    bne a0, v1, L00311ECC
    nop
    lb t1, 0x80(sp)
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    daddu a2, a1, zero
    daddu a3, zero, zero
    jal BasicString_ReplaceRange
    daddu t0, zero, zero
L00311ECC:
    lh a2, 0x64(sp)
L00311ED0:
    lw a1, 0x60(sp)
    ld a0, 0x68(sp)
    ld v1, 0x70(sp)
    sh a2, 0x38(a1)
    sd a0, 0x30(a1)
    sd v1, 0x28(a1)
L00311EE8:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

