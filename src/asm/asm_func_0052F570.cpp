/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00522DF0(void);
extern "C" void func_00529C50(void);
extern "C" void func_00529DB0(void);
extern "C" void func_0052CCB0(void);
extern "C" void func_0052E020(void);
extern "C" void func_0052E940(void);
extern "C" void func_0052F290(void);
extern "C" void func_005369A0(void);
extern "C" void func_005371F0(void);
#pragma schedule off
extern "C" asm void func_0052F570(void) {
    addiu sp, sp, -0x50
    lui v0, 0x8A
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x376C(v0)
    lw s1, 0x4(a0)
    lw s0, 0x4(a1)
    lw s3, 0x34(v0)
    slti at, s3, 0x1D
    bnez at, L0052F5C0
    daddu s2, a1, zero
    daddu a0, a2, zero
    daddu a1, s1, zero
    jal func_0052F290
    daddu a2, s0, zero
    b L0052F710
    nop
L0052F5C0:
    daddu a0, a2, zero
    daddu a1, zero, zero
    jal func_005369A0
    daddu a2, s3, zero
    blez s3, L0052F710
    daddu a1, zero, zero
    dsll32 v1, s3, 24
    dsra32 v1, v1, 24
    slti at, v1, 0x9
    bnez at, L0052F6C8
    addiu v0, s3, -0x8
    bltz v1, L0052F604
    daddu a0, zero, zero
    slti at, v1, 0x7F
    beqz at, L0052F604
    nop
    addiu a0, zero, 0x1
L0052F604:
    beqz a0, L0052F6C8
    nop
    lui v1, 0x8A
    daddu a0, zero, zero
    addiu v1, v1, -0x1380
L0052F618:
    addiu a2, a1, 0x1
    sb a0, 0x0(v1)
    dsll32 a3, a2, 24
    addiu a0, a0, 0x20
    addiu a2, a1, 0x2
    dsra32 a3, a3, 24
    dsll32 a2, a2, 24
    sll a3, a3, 2
    dsra32 a2, a2, 24
    sb a3, 0x1(v1)
    sll a2, a2, 2
    sb a2, 0x2(v1)
    addiu a2, a1, 0x3
    dsll32 a3, a2, 24
    addiu a2, a1, 0x4
    dsra32 a3, a3, 24
    dsll32 a2, a2, 24
    sll a3, a3, 2
    dsra32 a2, a2, 24
    sb a3, 0x3(v1)
    sll a2, a2, 2
    sb a2, 0x4(v1)
    addiu a2, a1, 0x5
    dsll32 a3, a2, 24
    addiu a2, a1, 0x6
    dsra32 a3, a3, 24
    dsll32 a2, a2, 24
    sll a3, a3, 2
    dsra32 a2, a2, 24
    sb a3, 0x5(v1)
    sll a2, a2, 2
    sb a2, 0x6(v1)
    addiu a2, a1, 0x7
    dsll32 a2, a2, 24
    addiu a1, a1, 0x8
    dsra32 a2, a2, 24
    dsll32 a1, a1, 24
    sll a2, a2, 2
    dsra32 a1, a1, 24
    sb a2, 0x7(v1)
    slt a2, a1, v0
    bnez a2, L0052F618
    addiu v1, v1, 0x8
    nop
L0052F6C8:
    dsll32 v1, a1, 24
    dsra32 v1, v1, 24
    slt at, v1, s3
    beqz at, L0052F710
    nop
    lui v0, 0x8A
    sll a0, v1, 2
    addiu v0, v0, -0x1380
    addu v1, v0, v1
L0052F6EC:
    addiu v0, a1, 0x1
    sb a0, 0x0(v1)
    dsll32 a1, v0, 24
    addiu a0, a0, 0x4
    dsra32 a1, a1, 24
    slt v0, a1, s3
    bnez v0, L0052F6EC
    addiu v1, v1, 0x1
    nop
L0052F710:
    lui v0, 0x8A
    lw a0, -0x36CC(v0)
    lui v0, 0x1
    ori v1, v0, 0xC000
    and v0, a0, v1
    beq v0, v1, L0052F8A4
    nop
    lui v0, 0x8A
    lw v0, -0x3700(v0)
    beqz v0, L0052F758
    nop
    lui v0, 0x8A
    lw v0, -0x36C0(v0)
    beqz v0, L0052F758
    nop
    ori v1, a0, 0x2000
    lui v0, 0x8A
    sw v1, -0x36CC(v0)
L0052F758:
    lui v0, 0x8A
    lw v1, 0x0(s0)
    lw a0, -0x36CC(v0)
    andi v0, v1, 0x2
    beqz v0, L0052F778
    lw a1, 0x0(s1)
    lw v0, 0x10(s1)
    or a1, a1, v0
L0052F778:
    andi v0, v1, 0x4
    beql v0, zero, L0052F790
    andi v0, v1, 0x8
    lw v0, 0x20(s1)
    or a1, a1, v0
    andi v0, v1, 0x8
L0052F790:
    beql v0, zero, L0052F7A4
    andi v0, a1, 0x2
    lw v0, 0x30(s1)
    or a1, a1, v0
    andi v0, a1, 0x2
L0052F7A4:
    beql v0, zero, L0052F7B0
    ori s0, a0, 0x1000
    ori s0, a0, 0x800
L0052F7B0:
    andi a0, a1, 0x400
    beql a0, zero, L0052F7C0
    ori s0, s0, 0x40
    ori s0, s0, 0x20
L0052F7C0:
    lui v0, 0x8A
    lw v1, -0x36DC(v0)
    andi v0, v1, 0xFC
    beqz v0, L0052F884
    nop
    andi v1, v1, 0xFF
    addiu v0, zero, 0x40
    beq v1, v0, L0052F830
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L0052F81C
    nop
    addiu v0, zero, 0x20
    beql v1, v0, L0052F804
    daddu a0, s0, zero
    b L0052F870
    lui v1, 0x8000
L0052F804:
    jal func_0052CCB0
    nop
    jal func_00529DB0
    daddu a0, v0, zero
    b L0052F86C
    nop
L0052F81C:
    lui v0, 0x8A
    jal func_00529DB0
    lw a0, -0x377C(v0)
    b L0052F86C
    nop
L0052F830:
    beql a0, zero, L0052F858
    lwc1 $f15, -0x40DC(gp)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lwc1 $f15, -0x40DC(gp)
    mtc1 zero, $f14
    jal func_00529C50
    mov.s $f13, $f12
    b L0052F86C
    nop
L0052F858:
    lui v0, 0x3F80
    mtc1 zero, $f13
    mtc1 v0, $f12
    jal func_00529C50
    mov.s $f14, $f13
L0052F86C:
    lui v1, 0x8000
L0052F870:
    lui v0, 0x1
    ori v1, v1, 0x1FFF
    ori v0, v0, 0x4000
    and v1, s0, v1
    or s0, v1, v0
L0052F884:
    lui v0, 0x8A
    lw v0, -0x36AC(v0)
    beq v0, s0, L0052F8A4
    nop
    lui v0, 0x8A
    daddu a0, s0, zero
    jal func_00522DF0
    sw s0, -0x36AC(v0)
L0052F8A4:
    lui v0, 0x8A
    lw v0, -0x36DC(v0)
    andi v0, v0, 0x4
    bnel v0, zero, L0052F918
    lw a1, 0x4(s2)
    jal func_005371F0
    nop
    lw a0, 0x0(s2)
    lui v1, 0x10
    beql a0, v1, L0052F924
    ld ra, 0x40(sp)
    lui v1, 0x8
    beq a0, v1, L0052F920
    nop
    lui v1, 0x4
    beq a0, v1, L0052F920
    nop
    lui v1, 0x2
    beql a0, v1, L0052F908
    lw a1, 0x4(s2)
    lui v1, 0x1
    beq a0, v1, L0052F920
    nop
    b L0052F920
    nop
L0052F908:
    jal func_0052E940
    daddu a0, s1, zero
    b L0052F920
    nop
L0052F918:
    jal func_0052E020
    daddu a0, s1, zero
L0052F920:
    ld ra, 0x40(sp)
L0052F924:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

