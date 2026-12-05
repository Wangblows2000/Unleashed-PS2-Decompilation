/* ASM FALLBACK: 1 C attempt did not reproduce the original (vector insert; sibling 0x002CC8E0 also needed asm) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010B540(void);
extern "C" void func_002CD5D0(void);
extern "C" void func_002D3180(void);
extern "C" void func_002D3210(void);
extern "C" void func_002D32A0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002D2D90(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    beqz s3, L002D3148
    sq s0, 0x0(sp)
    lui at, 0x333
    ori at, at, 0x3334
    sltu at, s3, at
    beqz at, L002D2E00
    nop
    lui v0, 0x333
    lw v1, 0x4(s5)
    ori v0, v0, 0x3333
    subu v0, v0, s3
    sltu at, v0, v1
    beql at, zero, L002D2E24
    lw a0, 0x4(s5)
L002D2E00:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x15E0
    jal func_0067B560
    nop
    lw a0, 0x4(s5)
L002D2E24:
    lw v0, 0x0(s5)
    addu v1, a0, s3
    sltu at, v0, v1
    bnel at, zero, L002D2FA0
    sw zero, 0xA0(sp)
    sll v0, a0, 2
    lw v1, 0x8(s5)
    addu a0, v0, a0
    sll a0, a0, 4
    addiu v0, zero, 0x50
    addu s0, v1, a0
    subu v1, s0, s4
    div v1, v0
    mflo s7
    sltu at, s7, s3
    beql at, zero, L002D2EF8
    sll v0, s3, 2
    b L002D2EA0
    daddu s1, s0, zero
L002D2E70:
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L002D2E90
    lw v0, 0x4(s5)
    daddu a0, v0, zero
    jal func_002D32A0
    daddu a1, s2, zero
    lw v0, 0x4(s5)
L002D2E90:
    addiu s1, s1, 0x50
    addiu s3, s3, -0x1
    addiu v0, v0, 0x1
    sw v0, 0x4(s5)
L002D2EA0:
    sltu at, s7, s3
    bnel at, zero, L002D2E70
    addiu a0, zero, 0x50
    b L002D2EE4
    daddu s6, s4, zero
L002D2EB4:
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L002D2ED4
    lw v0, 0x4(s5)
    daddu a0, v0, zero
    jal func_002D32A0
    daddu a1, s6, zero
    lw v0, 0x4(s5)
L002D2ED4:
    addiu s6, s6, 0x50
    addiu s1, s1, 0x50
    addiu v0, v0, 0x1
    sw v0, 0x4(s5)
L002D2EE4:
    sltu v0, s6, s0
    bnel v0, zero, L002D2EB4
    addiu a0, zero, 0x50
    b L002D2F8C
    daddu a0, s4, zero
L002D2EF8:
    daddu s6, s0, zero
    addu v0, v0, s3
    sll fp, v0, 4
    b L002D2F3C
    subu s1, s0, fp
L002D2F0C:
    jal func_0010B540
    daddu a1, s6, zero
    beql v0, zero, L002D2F2C
    lw v0, 0x4(s5)
    daddu a0, v0, zero
    jal func_002D32A0
    daddu a1, s1, zero
    lw v0, 0x4(s5)
L002D2F2C:
    addiu s1, s1, 0x50
    addiu s6, s6, 0x50
    addiu v0, v0, 0x1
    sw v0, 0x4(s5)
L002D2F3C:
    sltu v0, s1, s0
    bnel v0, zero, L002D2F0C
    addiu a0, zero, 0x50
    subu v1, s7, s3
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    subu v0, s0, v1
    sltu at, s2, v0
    bnel at, zero, L002D2F7C
    addu a1, s4, v1
    sltu at, s2, s0
    beqz at, L002D2F78
    nop
    addu s2, s2, fp
L002D2F78:
    addu a1, s4, v1
L002D2F7C:
    daddu a2, s0, zero
    jal func_002D3210
    daddu a0, s4, zero
    daddu a0, s4, zero
L002D2F8C:
    daddu a1, s3, zero
    jal func_002D3180
    daddu a2, s2, zero
    b L002D314C
    ld ra, 0x90(sp)
L002D2FA0:
    sw zero, 0xA4(sp)
    sw zero, 0xA8(sp)
    lw s0, 0x0(s5)
    beql s0, zero, L002D2FB4
    addiu s0, zero, 0x1
L002D2FB4:
    lui v0, 0x333
    b L002D2FD4
    ori v0, v0, 0x3333
L002D2FC0:
    ori at, at, 0x9999
    sltu at, s0, at
    beql at, zero, L002D2FD4
    daddu s0, v0, zero
    sll s0, s0, 1
L002D2FD4:
    sltu at, s0, v1
    bnel at, zero, L002D2FC0
    lui at, 0x199
    sll v0, s0, 2
    addu v0, v0, s0
    jal func_000D6BD0
    sll a0, v0, 4
    daddu s1, v0, zero
    bnel s1, zero, L002D3020
    sw s0, 0xA0(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1190
    jal func_0067B560
    nop
    sw s0, 0xA0(sp)
L002D3020:
    sw s1, 0xA8(sp)
    lw v1, 0x4(s5)
    lw s0, 0x8(s5)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 4
    b L002D3070
    addu s6, s0, v0
L002D3040:
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L002D3060
    lw v0, 0xA4(sp)
    daddu a0, v0, zero
    jal func_002D32A0
    daddu a1, s0, zero
    lw v0, 0xA4(sp)
L002D3060:
    addiu s0, s0, 0x50
    addiu s1, s1, 0x50
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L002D3070:
    sltu v0, s0, s4
    bnel v0, zero, L002D3040
    addiu a0, zero, 0x50
    b L002D30B4
    nop
L002D3084:
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L002D30A4
    lw v0, 0xA4(sp)
    daddu a0, v0, zero
    jal func_002D32A0
    daddu a1, s2, zero
    lw v0, 0xA4(sp)
L002D30A4:
    addiu s1, s1, 0x50
    addiu s3, s3, -0x1
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L002D30B4:
    bnel s3, zero, L002D3084
    addiu a0, zero, 0x50
    b L002D30F8
    sltu v0, s0, s6
L002D30C4:
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L002D30E4
    lw v0, 0xA4(sp)
    daddu a0, v0, zero
    jal func_002D32A0
    daddu a1, s0, zero
    lw v0, 0xA4(sp)
L002D30E4:
    addiu s0, s0, 0x50
    addiu s1, s1, 0x50
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
    sltu v0, s0, s6
L002D30F8:
    bnel v0, zero, L002D30C4
    addiu a0, zero, 0x50
    addiu v0, sp, 0xA0
    beql v0, s5, L002D3140
    addiu a0, sp, 0xA0
    lw v1, 0xA0(sp)
    lw v0, 0x0(s5)
    sw v0, 0xA0(sp)
    sw v1, 0x0(s5)
    lw v1, 0xA8(sp)
    lw v0, 0x8(s5)
    sw v0, 0xA8(sp)
    sw v1, 0x8(s5)
    lw v1, 0xA4(sp)
    lw v0, 0x4(s5)
    sw v0, 0xA4(sp)
    sw v1, 0x4(s5)
    addiu a0, sp, 0xA0
L002D3140:
    jal func_002CD5D0
    addiu a1, zero, -0x1
L002D3148:
    ld ra, 0x90(sp)
L002D314C:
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
    addiu sp, sp, 0xB0
}
#pragma schedule on

