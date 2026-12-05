/* ASM FALLBACK: same shape as 0x002FEA20; 11 C attempts on that shape did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_002FCA60(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002FF9E0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    beqz s2, L002FFEB8
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L002FFA44
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L002FFA68
    lw a1, 0x4(s4)
L002FFA44:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x2220
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L002FFA68:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L002FFCFC
    sw zero, 0x80(sp)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L002FFA9C
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L002FFA9C:
    sltu at, a2, s2
    beql at, zero, L002FFB50
    sll a1, s2, 3
    b L002FFAEC
    daddu a3, s5, zero
L002FFAB0:
    beql a3, zero, L002FFADC
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L002FFAD8
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FFAD8:
    lw v1, 0x4(s4)
L002FFADC:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FFAEC:
    sltu at, a2, s2
    bnez at, L002FFAB0
    nop
    b L002FFB3C
    daddu a1, s3, zero
L002FFB00:
    beql a3, zero, L002FFB2C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L002FFB28
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FFB28:
    lw v1, 0x4(s4)
L002FFB2C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FFB3C:
    sltu v1, a1, s5
    bnez v1, L002FFB00
    nop
    b L002FFC64
    nop
L002FFB50:
    daddu a3, s5, zero
    b L002FFB98
    subu t0, s5, a1
L002FFB5C:
    beql a3, zero, L002FFB88
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L002FFB84
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FFB84:
    lw v1, 0x4(s4)
L002FFB88:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FFB98:
    sltu v1, t0, s5
    bnez v1, L002FFB5C
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L002FFC58
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L002FFBCC
    nop
    addu s1, s1, a1
L002FFBCC:
    addu s6, s3, a0
    b L002FFC58
    nop
L002FFBD8:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L002FFC58
    nop
    beql s0, zero, L002FFC0C
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L002FFC0C:
    beql s4, zero, L002FFC58
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FFC54
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FFC54
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002FFC54:
    sw s0, 0x4(s5)
L002FFC58:
    sltu at, s3, s6
    bnel at, zero, L002FFBD8
    addiu s6, s6, -0x8
L002FFC64:
    b L002FFCEC
    nop
L002FFC6C:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L002FFCE8
    addiu s3, s3, 0x8
    beql s0, zero, L002FFC98
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L002FFC98:
    beql s4, zero, L002FFCE4
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FFCE0
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FFCE0
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002FFCE0:
    sw s0, 0x4(s3)
L002FFCE4:
    addiu s3, s3, 0x8
L002FFCE8:
    addiu s2, s2, -0x1
L002FFCEC:
    bnel s2, zero, L002FFC6C
    lw v1, 0x0(s1)
    b L002FFEBC
    ld ra, 0x70(sp)
L002FFCFC:
    sw zero, 0x84(sp)
    sw zero, 0x88(sp)
    lw s5, 0x0(s4)
    beql s5, zero, L002FFD10
    addiu s5, zero, 0x1
L002FFD10:
    lui v0, 0x1FFF
    b L002FFD30
    ori v0, v0, 0xFFFF
L002FFD1C:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L002FFD30
    daddu s5, v0, zero
    sll s5, s5, 1
L002FFD30:
    sltu at, s5, a0
    bnel at, zero, L002FFD1C
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L002FFD74
    sw s5, 0x80(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x2260
    jal func_0067B560
    nop
    sw s5, 0x80(sp)
L002FFD74:
    sw s0, 0x88(sp)
    lw v0, 0x4(s4)
    lw v1, 0x8(s4)
    sll v0, v0, 3
    b L002FFDC8
    addu v0, v1, v0
L002FFD8C:
    beql s0, zero, L002FFDB8
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002FFDB4
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FFDB4:
    lw a0, 0x84(sp)
L002FFDB8:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L002FFDC8:
    sltu a0, v1, s3
    bnez a0, L002FFD8C
    nop
    b L002FFE18
    nop
L002FFDDC:
    beql s0, zero, L002FFE08
    lw a0, 0x84(sp)
    lw a0, 0x0(s1)
    sw a0, 0x0(s0)
    lw a1, 0x4(s1)
    beqz a1, L002FFE04
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FFE04:
    lw a0, 0x84(sp)
L002FFE08:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L002FFE18:
    bnez s2, L002FFDDC
    nop
    b L002FFE68
    sltu a0, v1, v0
L002FFE28:
    beql s0, zero, L002FFE54
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002FFE50
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FFE50:
    lw a0, 0x84(sp)
L002FFE54:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
    sltu a0, v1, v0
L002FFE68:
    bnez a0, L002FFE28
    nop
    addiu v0, sp, 0x80
    beql v0, s4, L002FFEB0
    addiu a0, sp, 0x80
    lw v1, 0x80(sp)
    lw v0, 0x0(s4)
    sw v0, 0x80(sp)
    sw v1, 0x0(s4)
    lw v1, 0x88(sp)
    lw v0, 0x8(s4)
    sw v0, 0x88(sp)
    sw v1, 0x8(s4)
    lw v1, 0x84(sp)
    lw v0, 0x4(s4)
    sw v0, 0x84(sp)
    sw v1, 0x4(s4)
    addiu a0, sp, 0x80
L002FFEB0:
    jal func_002FCA60
    addiu a1, zero, -0x1
L002FFEB8:
    ld ra, 0x70(sp)
L002FFEBC:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

