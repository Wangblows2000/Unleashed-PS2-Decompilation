/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" void func_0067EB10(void);
extern "C" void func_0067EBC0(void);
extern "C" asm void func_0022BEA0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a2, zero
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    beqz s4, L_0022C124
    sq s0, 0x0(sp)
    ori at, zero, 0x0
    dsll at, at, 16
    dsll at, at, 16
    ori at, at, 0x8000
    dsll at, at, 16
    sltu at, s4, at
    beqz at, L_0022BF1C
    nop
    lui v1, 0x7FFF
    lw a0, 0x4(s5)
    ori v1, v1, 0xFFFF
    subu v1, v1, s4
    sltu at, v1, a0
    beql at, zero, L_0022BF40
    lw a0, 0x4(s5)
L_0022BF1C:
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6170
    jal func_0067B560
    nop
    lw a0, 0x4(s5)
L_0022BF40:
    lw v1, 0x0(s5)
    addu s0, a0, s4
    sltu at, v1, s0
    bnel at, zero, L_0022BFF8
    lw s1, 0x8(s5)
    lw v1, 0x8(s5)
    sll a0, a0, 1
    addu a1, v1, a0
    subu v1, a1, s2
    bgez v1, L_0022BF74
    sra a0, v1, 1
    addiu v1, v1, 0x1
    sra a0, v1, 1
L_0022BF74:
    subu v1, a0, s4
    sll v1, v1, 1
    subu v1, a1, v1
    sltu at, s3, v1
    bnez at, L_0022BFA0
    nop
    sltu at, s3, a1
    beqz at, L_0022BFA0
    nop
    sll v1, s4, 1
    addu s3, s3, v1
L_0022BFA0:
    beql a0, zero, L_0022BFDC
    daddu a0, s4, zero
    sll v0, s4, 1
    sll a2, a0, 1
    addu v0, a1, v0
    daddu a1, s2, zero
    jal func_0067EBC0
    subu a0, v0, a2
    daddu a0, s4, zero
    b L_0022BFDC
    nop
L_0022BFCC:
    lhu v1, 0x0(s3)
    addiu a0, a0, -0x1
    sh v1, 0x0(s2)
    addiu s2, s2, 0x2
L_0022BFDC:
    nop
    bnez a0, L_0022BFCC
    nop
    lw v1, 0x4(s5)
    addu v1, v1, s4
    b L_0022C124
    sw v1, 0x4(s5)
L_0022BFF8:
    subu v0, s2, s1
    bgez v0, L_0022C00C
    sra s6, v0, 1
    addiu v0, v0, 0x1
    sra s6, v0, 1
L_0022C00C:
    lw s2, 0x0(s5)
    beql s2, zero, L_0022C018
    addiu s2, zero, 0x1
L_0022C018:
    lui v0, 0x7FFF
    b L_0022C038
    ori v0, v0, 0xFFFF
L_0022C024:
    ori at, at, 0xFFFF
    sltu at, s2, at
    beql at, zero, L_0022C038
    daddu s2, v0, zero
    sll s2, s2, 1
L_0022C038:
    sltu at, s2, s0
    bnel at, zero, L_0022C024
    lui at, 0x3FFF
    sll a0, s2, 1
    jal func_000D6BD0
    addiu fp, s5, 0x8
    daddu s7, v0, zero
    bnel s7, zero, L_0022C080
    sw s7, 0x0(fp)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6190
    jal func_0067B560
    nop
    sw s7, 0x0(fp)
L_0022C080:
    sll s6, s6, 1
    lw v1, 0x8(s5)
    daddu a0, s4, zero
    b L_0022C0A4
    addu a1, v1, s6
L_0022C094:
    lhu v1, 0x0(s3)
    addiu a0, a0, -0x1
    sh v1, 0x0(a1)
    addiu a1, a1, 0x2
L_0022C0A4:
    nop
    bnez a0, L_0022C094
    nop
    beql s1, zero, L_0022C120
    sw s0, 0x4(s5)
    bgez s6, L_0022C0C8
    sra v0, s6, 1
    addiu v0, s6, 0x1
    sra v0, v0, 1
L_0022C0C8:
    lw a0, 0x8(s5)
    sll a2, v0, 1
    jal func_0067EB10
    daddu a1, s1, zero
    lw a0, 0x8(s5)
    sll v1, s4, 1
    lw v0, 0x4(s5)
    addu a1, s1, s6
    addu a0, a0, s6
    sll v0, v0, 1
    addu a0, a0, v1
    addu v0, s1, v0
    subu v1, v0, a1
    bgez v1, L_0022C10C
    sra v0, v1, 1
    addiu v0, v1, 0x1
    sra v0, v0, 1
L_0022C10C:
    jal func_0067EB10
    sll a2, v0, 1
    jal func_000D6BF0
    daddu a0, s1, zero
    sw s0, 0x4(s5)
L_0022C120:
    sw s2, 0x0(s5)
L_0022C124:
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
