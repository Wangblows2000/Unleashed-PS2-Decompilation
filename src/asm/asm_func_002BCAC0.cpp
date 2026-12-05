/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002BCAC0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    beqz s3, L002BCE6C
    sq s0, 0x0(sp)
    lui at, 0x2000
    sltu at, s3, at
    beqz at, L002BCB20
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s5)
    ori v1, v1, 0xFFFF
    subu v1, v1, s3
    sltu at, v1, a0
    beql at, zero, L002BCB44
    lw a1, 0x4(s5)
L002BCB20:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1D50
    jal func_0067B560
    nop
    lw a1, 0x4(s5)
L002BCB44:
    lw v1, 0x0(s5)
    addu a0, a1, s3
    sltu at, v1, a0
    bnel at, zero, L002BCCD0
    lw s1, 0x0(s5)
    lw v1, 0x8(s5)
    sll a0, a1, 3
    addu a2, v1, a0
    subu v1, a2, s4
    bgez v1, L002BCB78
    sra a0, v1, 3
    addiu v1, v1, 0x7
    sra a0, v1, 3
L002BCB78:
    sltu at, a0, s3
    beql at, zero, L002BCC0C
    sll a1, s3, 3
    b L002BCBB8
    daddu a1, a2, zero
L002BCB8C:
    beql a1, zero, L002BCBA8
    lw v1, 0x4(s5)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0x0(a1)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x4(a1)
    lw v1, 0x4(s5)
L002BCBA8:
    addiu a1, a1, 0x8
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002BCBB8:
    sltu at, a0, s3
    bnez at, L002BCB8C
    nop
    b L002BCBF8
    daddu a0, s4, zero
L002BCBCC:
    beql a1, zero, L002BCBE8
    lw v1, 0x4(s5)
    lwc1 $f0, 0x0(a0)
    swc1 $f0, 0x0(a1)
    lwc1 $f0, 0x4(a0)
    swc1 $f0, 0x4(a1)
    lw v1, 0x4(s5)
L002BCBE8:
    addiu a0, a0, 0x8
    addiu a1, a1, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002BCBF8:
    sltu v1, a0, a2
    bnez v1, L002BCBCC
    nop
    b L002BCCA4
    nop
L002BCC0C:
    daddu a3, a2, zero
    b L002BCC44
    subu t0, a2, a1
L002BCC18:
    beql a3, zero, L002BCC34
    lw v1, 0x4(s5)
    lwc1 $f0, 0x0(t0)
    swc1 $f0, 0x0(a3)
    lwc1 $f0, 0x4(t0)
    swc1 $f0, 0x4(a3)
    lw v1, 0x4(s5)
L002BCC34:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002BCC44:
    sltu v1, t0, a2
    bnez v1, L002BCC18
    nop
    subu v1, a0, s3
    sll a0, v1, 3
    subu v1, a2, a0
    sltu at, s2, v1
    bnel at, zero, L002BCC98
    addu v1, s4, a0
    sltu at, s2, a2
    beqz at, L002BCC78
    nop
    addu s2, s2, a1
L002BCC78:
    addu v1, s4, a0
    b L002BCC98
    nop
L002BCC84:
    addiu a2, a2, -0x8
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x0(a2)
    lwc1 $f0, 0x4(v1)
    swc1 $f0, 0x4(a2)
L002BCC98:
    sltu at, s4, v1
    bnel at, zero, L002BCC84
    addiu v1, v1, -0x8
L002BCCA4:
    b L002BCCC0
    nop
L002BCCAC:
    addiu s3, s3, -0x1
    swc1 $f0, 0x0(s4)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x4(s4)
    addiu s4, s4, 0x8
L002BCCC0:
    bnel s3, zero, L002BCCAC
    lwc1 $f0, 0x0(s2)
    b L002BCE70
    ld ra, 0x60(sp)
L002BCCD0:
    sw zero, 0x70(sp)
    sw zero, 0x74(sp)
    beqz s1, L002BCCE8
    sw zero, 0x78(sp)
    b L002BCCF0
    lui v0, 0x1FFF
L002BCCE8:
    addiu s1, zero, 0x1
    lui v0, 0x1FFF
L002BCCF0:
    b L002BCD0C
    ori v0, v0, 0xFFFF
L002BCCF8:
    ori at, at, 0xFFFF
    sltu at, s1, at
    beql at, zero, L002BCD0C
    daddu s1, v0, zero
    sll s1, s1, 1
L002BCD0C:
    sltu at, s1, a0
    bnel at, zero, L002BCCF8
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s1, 3
    daddu s0, v0, zero
    bnel s0, zero, L002BCD50
    lw v1, 0x4(s5)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1D10
    jal func_0067B560
    nop
    lw v1, 0x4(s5)
L002BCD50:
    lw a1, 0x8(s5)
    sw s1, 0x70(sp)
    sll v1, v1, 3
    sw s0, 0x78(sp)
    b L002BCD94
    addu a0, a1, v1
L002BCD68:
    beql s0, zero, L002BCD84
    lw v1, 0x74(sp)
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0x4(s0)
    lw v1, 0x74(sp)
L002BCD84:
    addiu a1, a1, 0x8
    addiu s0, s0, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
L002BCD94:
    sltu v1, a1, s4
    bnez v1, L002BCD68
    nop
    b L002BCDD4
    nop
L002BCDA8:
    beql s0, zero, L002BCDC4
    lw v1, 0x74(sp)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x4(s0)
    lw v1, 0x74(sp)
L002BCDC4:
    addiu s0, s0, 0x8
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
L002BCDD4:
    bnez s3, L002BCDA8
    nop
    b L002BCE14
    sltu v1, a1, a0
L002BCDE4:
    beql s0, zero, L002BCE00
    lw v1, 0x74(sp)
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0x4(s0)
    lw v1, 0x74(sp)
L002BCE00:
    addiu a1, a1, 0x8
    addiu s0, s0, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
    sltu v1, a1, a0
L002BCE14:
    bnez v1, L002BCDE4
    nop
    addiu v1, sp, 0x70
    beql v1, s5, L002BCE5C
    lw a0, 0x78(sp)
    lw a2, 0x70(sp)
    lw v1, 0x0(s5)
    lw a1, 0x78(sp)
    lw a0, 0x74(sp)
    sw v1, 0x70(sp)
    sw a2, 0x0(s5)
    lw v1, 0x8(s5)
    sw v1, 0x78(sp)
    sw a1, 0x8(s5)
    lw v1, 0x4(s5)
    sw a0, 0x4(s5)
    sw v1, 0x74(sp)
    lw a0, 0x78(sp)
L002BCE5C:
    beqz a0, L002BCE6C
    sw zero, 0x74(sp)
    jal func_000D6BF0
    nop
L002BCE6C:
    ld ra, 0x60(sp)
L002BCE70:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

