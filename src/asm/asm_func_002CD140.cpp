/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002CD140(void) {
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
    beqz s3, L002CD4B8
    sq s0, 0x0(sp)
    lui at, 0x4000
    sltu at, s3, at
    beqz at, L002CD1A0
    nop
    lui v1, 0x3FFF
    lw a0, 0x4(s5)
    ori v1, v1, 0xFFFF
    subu v1, v1, s3
    sltu at, v1, a0
    beql at, zero, L002CD1C4
    lw a1, 0x4(s5)
L002CD1A0:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x15E0
    jal func_0067B560
    nop
    lw a1, 0x4(s5)
L002CD1C4:
    lw v1, 0x0(s5)
    addu a0, a1, s3
    sltu at, v1, a0
    bnel at, zero, L002CD334
    lw s1, 0x0(s5)
    lw v1, 0x8(s5)
    sll a0, a1, 2
    addu a2, v1, a0
    subu v1, a2, s4
    bgez v1, L002CD1F8
    sra a0, v1, 2
    addiu v1, v1, 0x3
    sra a0, v1, 2
L002CD1F8:
    sltu at, a0, s3
    beql at, zero, L002CD27C
    sll a1, s3, 2
    b L002CD230
    daddu a1, a2, zero
L002CD20C:
    beql a1, zero, L002CD220
    lw v1, 0x4(s5)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0x0(a1)
    lw v1, 0x4(s5)
L002CD220:
    addiu a1, a1, 0x4
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002CD230:
    sltu at, a0, s3
    bnez at, L002CD20C
    nop
    b L002CD268
    daddu a0, s4, zero
L002CD244:
    beql a1, zero, L002CD258
    lw v1, 0x4(s5)
    lwc1 $f0, 0x0(a0)
    swc1 $f0, 0x0(a1)
    lw v1, 0x4(s5)
L002CD258:
    addiu a0, a0, 0x4
    addiu a1, a1, 0x4
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002CD268:
    sltu v1, a0, a2
    bnez v1, L002CD244
    nop
    b L002CD308
    nop
L002CD27C:
    daddu a3, a2, zero
    b L002CD2AC
    subu t0, a2, a1
L002CD288:
    beql a3, zero, L002CD29C
    lw v1, 0x4(s5)
    lwc1 $f0, 0x0(t0)
    swc1 $f0, 0x0(a3)
    lw v1, 0x4(s5)
L002CD29C:
    addiu t0, t0, 0x4
    addiu a3, a3, 0x4
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002CD2AC:
    sltu v1, t0, a2
    bnez v1, L002CD288
    nop
    subu v1, a0, s3
    sll a0, v1, 2
    subu v1, a2, a0
    sltu at, s2, v1
    bnel at, zero, L002CD2FC
    addu a0, s4, a0
    sltu at, s2, a2
    beqz at, L002CD2E0
    nop
    addu s2, s2, a1
L002CD2E0:
    addu a0, s4, a0
    b L002CD2FC
    nop
L002CD2EC:
    addiu a0, a0, -0x4
    addiu a2, a2, -0x4
    lw v1, 0x0(a0)
    sw v1, 0x0(a2)
L002CD2FC:
    sltu at, s4, a0
    bnez at, L002CD2EC
    nop
L002CD308:
    b L002CD324
    nop
L002CD310:
    lw v1, 0x0(s2)
    addiu s3, s3, -0x1
    sw v1, 0x0(s4)
    addiu s4, s4, 0x4
    nop
L002CD324:
    bnez s3, L002CD310
    nop
    b L002CD4BC
    ld ra, 0x60(sp)
L002CD334:
    sw zero, 0x70(sp)
    sw zero, 0x74(sp)
    beqz s1, L002CD34C
    sw zero, 0x78(sp)
    b L002CD354
    lui v0, 0x3FFF
L002CD34C:
    addiu s1, zero, 0x1
    lui v0, 0x3FFF
L002CD354:
    b L002CD370
    ori v0, v0, 0xFFFF
L002CD35C:
    ori at, at, 0xFFFF
    sltu at, s1, at
    beql at, zero, L002CD370
    daddu s1, v0, zero
    sll s1, s1, 1
L002CD370:
    sltu at, s1, a0
    bnel at, zero, L002CD35C
    lui at, 0x1FFF
    jal func_000D6BD0
    sll a0, s1, 2
    daddu s0, v0, zero
    bnel s0, zero, L002CD3B4
    lw v1, 0x4(s5)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1150
    jal func_0067B560
    nop
    lw v1, 0x4(s5)
L002CD3B4:
    lw a1, 0x8(s5)
    sw s1, 0x70(sp)
    sll v1, v1, 2
    sw s0, 0x78(sp)
    b L002CD3F0
    addu a0, a1, v1
L002CD3CC:
    beql s0, zero, L002CD3E0
    lw v1, 0x74(sp)
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(s0)
    lw v1, 0x74(sp)
L002CD3E0:
    addiu a1, a1, 0x4
    addiu s0, s0, 0x4
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
L002CD3F0:
    sltu v1, a1, s4
    bnez v1, L002CD3CC
    nop
    b L002CD428
    nop
L002CD404:
    beql s0, zero, L002CD418
    lw v1, 0x74(sp)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0x0(s0)
    lw v1, 0x74(sp)
L002CD418:
    addiu s0, s0, 0x4
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
L002CD428:
    bnez s3, L002CD404
    nop
    b L002CD460
    sltu v1, a1, a0
L002CD438:
    beql s0, zero, L002CD44C
    lw v1, 0x74(sp)
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(s0)
    lw v1, 0x74(sp)
L002CD44C:
    addiu a1, a1, 0x4
    addiu s0, s0, 0x4
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
    sltu v1, a1, a0
L002CD460:
    bnez v1, L002CD438
    nop
    addiu v1, sp, 0x70
    beql v1, s5, L002CD4A8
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
L002CD4A8:
    beqz a0, L002CD4B8
    sw zero, 0x74(sp)
    jal func_000D6BF0
    nop
L002CD4B8:
    ld ra, 0x60(sp)
L002CD4BC:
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

