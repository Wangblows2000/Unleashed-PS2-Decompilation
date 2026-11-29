/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0015B5A0(void);
extern "C" void func_0067DB18(void);
#pragma schedule off
extern "C" asm void func_0015B810(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a3, zero
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw s3, 0x0(a1)
    addiu v0, s3, -0x100
    sltiu at, v0, 0xD
    beqz at, L0015BE2C
    daddu s0, a2, zero
    lui v1, 0x7B
    sll v0, v0, 2
    addiu v1, v1, -0x3260
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lw a1, 0x8(s1)
    addiu v0, zero, -0x1
    lw v1, 0xC(s1)
    daddu s4, zero, zero
    daddu s7, s0, zero
    sra a0, a1, 16
    andi s6, a1, 0xFFFF
    beq v1, v0, L0015B8AC
    andi s3, a0, 0xFFFF
    lw v0, 0x14(s2)
    sll v1, v1, 4
    b L0015B9C4
    addu s5, v0, v1
L0015B8AC:
    b L0015B9C4
    daddu s5, fp, zero
L0015B8B4:
    lw v1, 0x4(s1)
L0015B8B8:
    daddu a2, s0, zero
    lw v0, 0x14(s2)
    daddu a0, s2, zero
    daddu a3, s5, zero
    sll v1, v1, 4
    jal func_0015B810
    addu a1, v0, v1
    beqz v0, L0015B9DC
    daddu s0, v0, zero
    addiu s4, s4, 0x1
    beqz s5, L0015B9AC
    daddu s7, s0, zero
    lw v1, 0x0(s5)
    addiu v0, zero, 0x100
    bnel v1, v0, L0015B918
    lw v0, 0xC(s5)
    bnel v1, v0, L0015B9B0
    lw v0, 0x0(s2)
    lw v0, 0x8(s5)
    sra v0, v0, 16
    andi v0, v0, 0xFFFF
    beqz v0, L0015B9AC
    nop
    lw v0, 0xC(s5)
L0015B918:
    addiu v1, zero, -0x1
    beq v0, v1, L0015B934
    daddu a3, zero, zero
    sll v1, v0, 4
    lw v0, 0x14(s2)
    b L0015B954
    addu a3, v0, v1
L0015B934:
    beql fp, zero, L0015B958
    daddu a0, s2, zero
    lw v0, 0xC(fp)
    beq v0, v1, L0015B954
    nop
    sll v1, v0, 4
    lw v0, 0x14(s2)
    addu a3, v0, v1
L0015B954:
    daddu a0, s2, zero
L0015B958:
    daddu a1, s5, zero
    jal func_0015B810
    daddu a2, s0, zero
    beqz v0, L0015B9AC
    nop
    bnel s3, s6, L0015B980
    slt v0, s4, s3
    beq s3, s4, L0015B9DC
    nop
    slt v0, s4, s3
L0015B980:
    bnel v0, zero, L0015B998
    slt v0, s4, s3
    ori v0, zero, 0xFFFF
    beq s6, v0, L0015B9DC
    nop
    slt v0, s4, s3
L0015B998:
    bnez v0, L0015B9AC
    nop
    slt at, s6, s4
    beqz at, L0015B9DC
    nop
L0015B9AC:
    lw v0, 0x0(s2)
L0015B9B0:
    sltu v0, s0, v0
    xori v0, v0, 0x1
    xori v0, v0, 0x1
    beqz v0, L0015B9DC
    nop
L0015B9C4:
    ori v0, zero, 0xFFFF
    beql s4, v0, L0015B8B8
    lw v1, 0x4(s1)
    slt v0, s4, s6
    bnez v0, L0015B8B4
    nop
L0015B9DC:
    bnel s3, s6, L0015B9F8
    slt v0, s4, s3
    bne s3, s4, L0015B9F4
    nop
    b L0015BE44
    daddu v0, s7, zero
L0015B9F4:
    slt v0, s4, s3
L0015B9F8:
    bnel v0, zero, L0015BA18
    slt v0, s4, s3
    ori v0, zero, 0xFFFF
    bne s6, v0, L0015BA14
    nop
    b L0015BE44
    daddu v0, s7, zero
L0015BA14:
    slt v0, s4, s3
L0015BA18:
    bnel v0, zero, L0015BE44
    daddu v0, zero, zero
    slt at, s6, s4
    bnez at, L0015BA34
    nop
    b L0015BE44
    daddu v0, s7, zero
L0015BA34:
    daddu v0, zero, zero
    b L0015BE44
    nop
    lw a0, 0x4(s1)
    daddu v0, s0, zero
    lw v1, 0x14(s2)
    sll a0, a0, 4
    b L0015BA74
    addu s3, v1, a0
    lw a0, 0xC(s3)
L0015BA5C:
    addiu v1, zero, -0x1
    beq a0, v1, L0015BE44
    nop
    lw v1, 0x14(s2)
    sll a0, a0, 4
    addu s3, v1, a0
L0015BA74:
    daddu a0, s2, zero
    daddu a1, s3, zero
    daddu a2, v0, zero
    jal func_0015B810
    daddu a3, zero, zero
    bnel v0, zero, L0015BA5C
    lw a0, 0xC(s3)
    lw v1, 0x8(s1)
    lw v0, 0x14(s2)
    sll v1, v1, 4
    b L0015BAD0
    addu s1, v0, v1
L0015BAA4:
    lw v1, 0xC(s1)
    addiu v0, zero, -0x1
    beql v1, v0, L0015BE44
    daddu v0, s0, zero
    lw v0, 0x14(s2)
    sll v1, v1, 4
    b L0015BAD0
    addu s1, v0, v1
    daddu v0, s0, zero
    b L0015BE44
    nop
L0015BAD0:
    daddu a2, s0, zero
    daddu a0, s2, zero
    daddu a1, s1, zero
    jal func_0015B810
    daddu a3, zero, zero
    bnez v0, L0015BAA4
    daddu s0, v0, zero
    b L0015BE44
    daddu v0, zero, zero
    lw a0, 0x4(s1)
    addiu v0, zero, 0x103
    lw v1, 0x14(s2)
    addiu s4, zero, -0x1
    sll a0, a0, 4
    beq s3, v0, L0015BB40
    addu s5, v1, a0
    lw v0, 0x8(s1)
    lw v1, 0x28(s2)
    bnel v0, v1, L0015BB44
    lw v1, 0xC(s5)
    lw v0, 0x24(s2)
    daddu s4, v1, zero
    sll v1, v1, 3
    addu v0, v0, v1
    sw s0, 0x0(v0)
    lw v0, 0x28(s2)
    addiu v0, v0, 0x1
    sw v0, 0x28(s2)
L0015BB40:
    lw v1, 0xC(s5)
L0015BB44:
    addiu v0, zero, -0x1
    beql v1, v0, L0015BB64
    daddu a3, fp, zero
    lw v0, 0x14(s2)
    sll v1, v1, 4
    b L0015BB64
    addu a3, v0, v1
    daddu a3, fp, zero
L0015BB64:
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal func_0015B810
    daddu a1, s5, zero
    bnez v0, L0015BBB0
    daddu s0, v0, zero
    addiu v0, zero, -0x1
    beql s4, v0, L0015BE44
    daddu v0, zero, zero
    lw v0, 0x24(s2)
    sll v1, s4, 3
    addu v0, v0, v1
    sw zero, 0x0(v0)
    lw v0, 0x24(s2)
    addu v0, v1, v0
    sw zero, 0x4(v0)
    daddu v0, zero, zero
    b L0015BE44
    nop
L0015BBB0:
    lw v1, 0xC(s5)
    addiu v0, zero, -0x1
    beql v1, v0, L0015BBD8
    addiu v0, zero, -0x1
    lw v0, 0x14(s2)
    sll v1, v1, 4
    addu s5, v0, v1
    bnez s5, L0015BB40
    nop
    addiu v0, zero, -0x1
L0015BBD8:
    beql s4, v0, L0015BE44
    daddu v0, s0, zero
    lw v0, 0x24(s2)
    sll v1, s4, 3
    addu v1, v0, v1
    lw v0, 0x0(v1)
    subu v0, s0, v0
    sw v0, 0x4(v1)
    daddu v0, s0, zero
    b L0015BE44
    nop
    lw v0, 0x4(s2)
    bnel s0, v0, L0015BC24
    lw v0, 0x0(s2)
    jal func_0067DB18
    lb a0, 0x0(s0)
    beql v0, zero, L0015BC88
    lw v1, 0x4(s1)
    lw v0, 0x0(s2)
L0015BC24:
    bnel s0, v0, L0015BC40
    lb a0, 0x0(s0)
    jal func_0067DB18
    lb a0, -0x1(s0)
    beqz v0, L0015BC84
    nop
    lb a0, 0x0(s0)
L0015BC40:
    jal func_0067DB18
    nop
    bnel v0, zero, L0015BC64
    lb a0, 0x0(s0)
    jal func_0067DB18
    lb a0, 0x1(s0)
    bnez v0, L0015BC84
    nop
    lb a0, 0x0(s0)
L0015BC64:
    jal func_0067DB18
    nop
    beql v0, zero, L0015BCB0
    lw v1, 0x4(s1)
    jal func_0067DB18
    lb a0, 0x1(s0)
    bnez v0, L0015BCAC
    nop
L0015BC84:
    lw v1, 0x4(s1)
L0015BC88:
    addiu v0, zero, 0x62
    bnel v1, v0, L0015BCA0
    daddu s0, zero, zero
    b L0015BCA4
    daddu v0, s0, zero
    daddu s0, zero, zero
L0015BCA0:
    daddu v0, s0, zero
L0015BCA4:
    b L0015BE44
    nop
L0015BCAC:
    lw v1, 0x4(s1)
L0015BCB0:
    addiu v0, zero, 0x62
    bne v1, v0, L0015BCC0
    nop
    daddu s0, zero, zero
L0015BCC0:
    b L0015BE44
    daddu v0, s0, zero
    lw v0, 0x4(s2)
    bnel s0, v0, L0015BCE0
    daddu s0, zero, zero
    b L0015BCE4
    daddu v0, s0, zero
    daddu s0, zero, zero
L0015BCE0:
    daddu v0, s0, zero
L0015BCE4:
    b L0015BE44
    nop
    lw v0, 0x0(s2)
    bnel s0, v0, L0015BD04
    daddu s0, zero, zero
    b L0015BD08
    daddu v0, s0, zero
    daddu s0, zero, zero
L0015BD04:
    daddu v0, s0, zero
L0015BD08:
    b L0015BE44
    nop
    b L0015BE44
    addiu v0, s0, 0x1
    lw v1, 0x4(s1)
    lw v0, 0x14(s2)
    lb s1, 0x0(s0)
    sll v1, v1, 4
    addu s4, v0, v1
    lw v1, 0x0(s4)
L0015BD30:
    addiu v0, zero, 0x106
    beql v1, v0, L0015BD7C
    lw a0, 0x4(s4)
    addiu v0, zero, 0x108
    beql v1, v0, L0015BD54
    lw v0, 0x4(s4)
    b L0015BD94
    nop
    lw v0, 0x4(s4)
L0015BD54:
    slt v0, s1, v0
    bnel v0, zero, L0015BDA8
    lw v1, 0xC(s4)
    lw v0, 0x8(s4)
    slt at, v0, s1
    bnez at, L0015BDA4
    nop
    b L0015BDCC
    addiu v0, zero, 0x1
    lw a0, 0x4(s4)
L0015BD7C:
    jal func_0015B5A0
    daddu a1, s1, zero
    beqz v0, L0015BDA4
    nop
    b L0015BDCC
    addiu v0, zero, 0x1
L0015BD94:
    bne s1, v1, L0015BDA4
    nop
    b L0015BDCC
    addiu v0, zero, 0x1
L0015BDA4:
    lw v1, 0xC(s4)
L0015BDA8:
    addiu v0, zero, -0x1
    beql v1, v0, L0015BDCC
    daddu v0, zero, zero
    lw v0, 0x14(s2)
    sll v1, v1, 4
    addu s4, v0, v1
    bnel s4, zero, L0015BD30
    lw v1, 0x0(s4)
    daddu v0, zero, zero
L0015BDCC:
    beql v0, zero, L0015BDE4
    xori v0, s3, 0x107
    xori v0, s3, 0x105
    b L0015BDE8
    sltiu v0, v0, 0x1
    xori v0, s3, 0x107
L0015BDE4:
    sltiu v0, v0, 0x1
L0015BDE8:
    beql v0, zero, L0015BE44
    daddu v0, zero, zero
    b L0015BE44
    addiu v0, s0, 0x1
    daddu v0, zero, zero
    b L0015BE44
    nop
    lb a1, 0x0(s0)
    jal func_0015B5A0
    lw a0, 0x4(s1)
    beql v0, zero, L0015BE24
    daddu v0, zero, zero
    b L0015BE24
    addiu v0, s0, 0x1
    daddu v0, zero, zero
L0015BE24:
    b L0015BE44
    nop
L0015BE2C:
    lb v0, 0x0(s0)
    beql v0, s3, L0015BE44
    addiu v0, s0, 0x1
    b L0015BE44
    daddu v0, zero, zero
    addiu v0, s0, 0x1
L0015BE44:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

