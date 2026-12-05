/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_002A76A0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002A6D20(void) {
    addiu sp, sp, -0x80
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    beqz s1, L002A70D0
    daddu s0, a3, zero
    lui at, 0x1000
    sltu at, s1, at
    beqz at, L002A6D80
    nop
    lui v1, 0xFFF
    lw a0, 0x4(s3)
    ori v1, v1, 0xFFFF
    subu v1, v1, s1
    sltu at, v1, a0
    beql at, zero, L002A6DA4
    lw a1, 0x4(s3)
L002A6D80:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x3100
    jal func_0067B560
    nop
    lw a1, 0x4(s3)
L002A6DA4:
    lw v1, 0x0(s3)
    addu a0, a1, s1
    sltu at, v1, a0
    bnel at, zero, L002A6F30
    sw zero, 0x70(sp)
    lw v1, 0x8(s3)
    sll a0, a1, 4
    addu v1, v1, a0
    subu a0, v1, s2
    bgez a0, L002A6DD8
    sra a3, a0, 4
    addiu a0, a0, 0xF
    sra a3, a0, 4
L002A6DD8:
    sltu at, a3, s1
    beql at, zero, L002A6E6C
    sll a2, s1, 4
    b L002A6E18
    daddu t0, v1, zero
L002A6DEC:
    beql t0, zero, L002A6E08
    lw a0, 0x4(s3)
    ld a1, 0x0(s0)
    ld a0, 0x8(s0)
    sd a1, 0x0(t0)
    sd a0, 0x8(t0)
    lw a0, 0x4(s3)
L002A6E08:
    addiu t0, t0, 0x10
    addiu s1, s1, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L002A6E18:
    sltu at, a3, s1
    bnez at, L002A6DEC
    nop
    b L002A6E58
    daddu a2, s2, zero
L002A6E2C:
    beql t0, zero, L002A6E48
    lw a0, 0x4(s3)
    ld a1, 0x0(a2)
    ld a0, 0x8(a2)
    sd a1, 0x0(t0)
    sd a0, 0x8(t0)
    lw a0, 0x4(s3)
L002A6E48:
    addiu a2, a2, 0x10
    addiu t0, t0, 0x10
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L002A6E58:
    sltu a0, a2, v1
    bnez a0, L002A6E2C
    nop
    b L002A6F04
    nop
L002A6E6C:
    daddu t0, v1, zero
    b L002A6EA4
    subu t1, v1, a2
L002A6E78:
    beql t0, zero, L002A6E94
    lw a0, 0x4(s3)
    ld a1, 0x0(t1)
    ld a0, 0x8(t1)
    sd a1, 0x0(t0)
    sd a0, 0x8(t0)
    lw a0, 0x4(s3)
L002A6E94:
    addiu t1, t1, 0x10
    addiu t0, t0, 0x10
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L002A6EA4:
    sltu a0, t1, v1
    bnez a0, L002A6E78
    nop
    subu a0, a3, s1
    sll a1, a0, 4
    subu a0, v1, a1
    sltu at, s0, a0
    bnel at, zero, L002A6EF8
    addu a2, s2, a1
    sltu at, s0, v1
    beqz at, L002A6ED8
    nop
    addu s0, s0, a2
L002A6ED8:
    addu a2, s2, a1
    b L002A6EF8
    nop
L002A6EE4:
    addiu v1, v1, -0x10
    ld a1, 0x0(a2)
    ld a0, 0x8(a2)
    sd a1, 0x0(v1)
    sd a0, 0x8(v1)
L002A6EF8:
    sltu at, s2, a2
    bnel at, zero, L002A6EE4
    addiu a2, a2, -0x10
L002A6F04:
    b L002A6F20
    nop
L002A6F0C:
    addiu s1, s1, -0x1
    ld v1, 0x8(s0)
    sd a0, 0x0(s2)
    sd v1, 0x8(s2)
    addiu s2, s2, 0x10
L002A6F20:
    bnel s1, zero, L002A6F0C
    ld a0, 0x0(s0)
    b L002A70D4
    ld ra, 0x60(sp)
L002A6F30:
    sw zero, 0x74(sp)
    sw zero, 0x78(sp)
    lw s5, 0x0(s3)
    beql s5, zero, L002A6F44
    addiu s5, zero, 0x1
L002A6F44:
    lui v0, 0xFFF
    b L002A6F64
    ori v0, v0, 0xFFFF
L002A6F50:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L002A6F64
    daddu s5, v0, zero
    sll s5, s5, 1
L002A6F64:
    sltu at, s5, a0
    bnel at, zero, L002A6F50
    lui at, 0x7FF
    jal func_000D6BD0
    sll a0, s5, 4
    daddu s4, v0, zero
    bnel s4, zero, L002A6FA8
    sw s5, 0x70(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x30A0
    jal func_0067B560
    nop
    sw s5, 0x70(sp)
L002A6FA8:
    sw s4, 0x78(sp)
    lw v0, 0x4(s3)
    lw a1, 0x8(s3)
    sll v0, v0, 4
    b L002A6FEC
    addu a0, a1, v0
L002A6FC0:
    beql s4, zero, L002A6FDC
    lw v0, 0x74(sp)
    ld v1, 0x0(a1)
    ld v0, 0x8(a1)
    sd v1, 0x0(s4)
    sd v0, 0x8(s4)
    lw v0, 0x74(sp)
L002A6FDC:
    addiu a1, a1, 0x10
    addiu s4, s4, 0x10
    addiu v0, v0, 0x1
    sw v0, 0x74(sp)
L002A6FEC:
    sltu v0, a1, s2
    bnez v0, L002A6FC0
    nop
    b L002A702C
    nop
L002A7000:
    beql s4, zero, L002A701C
    lw v0, 0x74(sp)
    ld v1, 0x0(s0)
    ld v0, 0x8(s0)
    sd v1, 0x0(s4)
    sd v0, 0x8(s4)
    lw v0, 0x74(sp)
L002A701C:
    addiu s4, s4, 0x10
    addiu s1, s1, -0x1
    addiu v0, v0, 0x1
    sw v0, 0x74(sp)
L002A702C:
    bnez s1, L002A7000
    nop
    b L002A706C
    sltu v0, a1, a0
L002A703C:
    beql s4, zero, L002A7058
    lw v0, 0x74(sp)
    ld v1, 0x0(a1)
    ld v0, 0x8(a1)
    sd v1, 0x0(s4)
    sd v0, 0x8(s4)
    lw v0, 0x74(sp)
L002A7058:
    addiu a1, a1, 0x10
    addiu s4, s4, 0x10
    addiu v0, v0, 0x1
    sw v0, 0x74(sp)
    sltu v0, a1, a0
L002A706C:
    bnez v0, L002A703C
    nop
    addiu v0, sp, 0x70
    beql v0, s3, L002A70B4
    addiu a0, sp, 0x70
    lw v1, 0x70(sp)
    lw v0, 0x0(s3)
    sw v0, 0x70(sp)
    sw v1, 0x0(s3)
    lw v1, 0x78(sp)
    lw v0, 0x8(s3)
    sw v0, 0x78(sp)
    sw v1, 0x8(s3)
    lw v1, 0x74(sp)
    lw v0, 0x4(s3)
    sw v0, 0x74(sp)
    sw v1, 0x4(s3)
    addiu a0, sp, 0x70
L002A70B4:
    jal func_002A76A0
    nop
    lw a0, 0x78(sp)
    beqz a0, L002A70D0
    nop
    jal func_000D6BF0
    nop
L002A70D0:
    ld ra, 0x60(sp)
L002A70D4:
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

