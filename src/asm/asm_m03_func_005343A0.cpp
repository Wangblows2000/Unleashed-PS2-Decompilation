/* ASM FALLBACK: C attempt did not reproduce the original scheduling (no branch-likely) */
#include "common.h"
extern "C" void func_005341F0(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void func_005343A0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, zero, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s2, 0x0(a1)
L005343C8:
    lui v0, 0x5347
    lw s1, 0x4(a1)
    ori v0, v0, 0x4552
    beq s2, v0, L00534480
    addiu s0, a1, 0x8
    lui v0, 0x4D50
    ori v0, v0, 0x4954
    beq s2, v0, L00534480
    nop
    lui v0, 0x5350
    ori v0, v0, 0x4954
    beq s2, v0, L00534480
    nop
    lui v0, 0x5849
    ori v0, v0, 0x4247
    beq s2, v0, L00534460
    nop
    lui v0, 0x5452
    ori v0, v0, 0x5650
    beq s2, v0, L00534428
    nop
    b L00534490
    nop
    nop
L00534428:
    addiu a0, s4, 0x8
    daddu a1, s0, zero
    jal func_0067EB10
    addiu a2, zero, 0x8
    lhu a0, 0x8(s4)
    lhu a1, 0xC(s4)
    jal func_005341F0
    addiu a2, s1, -0x8
    sh v0, 0xA(s4)
    addiu s3, s0, 0x8
    addiu v0, zero, -0x4
    and v0, s1, v0
    b L00534498
    addu a1, s0, v0
L00534460:
    daddu a0, s4, zero
    daddu a1, s0, zero
    jal func_0067EB10
    addiu a2, zero, 0x8
    addiu v0, zero, -0x4
    and v0, s1, v0
    b L00534498
    addu a1, s0, v0
L00534480:
    addiu v0, zero, -0x4
    and v0, s1, v0
    b L00534498
    addu a1, s0, v0
L00534490:
    b L005344AC
    daddu v0, zero, zero
L00534498:
    lui v0, 0x5452
    ori v0, v0, 0x5650
    bnel s2, v0, L005343C8
    lw s2, 0x0(a1)
    daddu v0, s3, zero
L005344AC:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

