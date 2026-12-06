/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void Vector24_InsertFill(void) {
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
    beqz s1, L000E0B84
    daddu s0, a3, zero
    lui at, 0xAAA
    ori at, at, 0xAAAB
    sltu at, s1, at
    beqz at, L000E0714
    nop
    lui v1, 0xAAA
    lw a0, 0x4(s3)
    ori v1, v1, 0xAAAA
    subu v1, v1, s1
    sltu at, v1, a0
    beql at, zero, L000E0738
    lw a1, 0x4(s3)
L000E0714:
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6D40
    jal func_0067B560
    nop
    lw a1, 0x4(s3)
L000E0738:
    lw v1, 0x0(s3)
    addu a0, a1, s1
    sltu at, v1, a0
    bnel at, zero, L000E0978
    lw s5, 0x0(s3)
    sll a0, a1, 1
    lw v1, 0x8(s3)
    addu a1, a0, a1
    sll a1, a1, 3
    addiu a0, zero, 0x18
    addu v1, v1, a1
    subu a1, v1, s2
    div a1, a0
    mflo a1
    sltu at, a1, s1
    beql at, zero, L000E0844
    sll a0, s1, 1
    b L000E07D0
    daddu a2, v1, zero
L000E0784:
    beql a2, zero, L000E07C0
    lw a0, 0x4(s3)
    lw a0, 0x0(s0)
    sw a0, 0x0(a2)
    lwc1 $f3, 0x4(s0)
    lwc1 $f2, 0x8(s0)
    lwc1 $f1, 0xC(s0)
    lwc1 $f0, 0x10(s0)
    swc1 $f3, 0x4(a2)
    swc1 $f2, 0x8(a2)
    swc1 $f1, 0xC(a2)
    swc1 $f0, 0x10(a2)
    lw a0, 0x14(s0)
    sw a0, 0x14(a2)
    lw a0, 0x4(s3)
L000E07C0:
    addiu a2, a2, 0x18
    addiu s1, s1, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L000E07D0:
    sltu at, a1, s1
    bnez at, L000E0784
    nop
    b L000E0830
    daddu a1, s2, zero
L000E07E4:
    beql a2, zero, L000E0820
    lw a0, 0x4(s3)
    lw a0, 0x0(a1)
    sw a0, 0x0(a2)
    lwc1 $f3, 0x4(a1)
    lwc1 $f2, 0x8(a1)
    lwc1 $f1, 0xC(a1)
    lwc1 $f0, 0x10(a1)
    swc1 $f3, 0x4(a2)
    swc1 $f2, 0x8(a2)
    swc1 $f1, 0xC(a2)
    swc1 $f0, 0x10(a2)
    lw a0, 0x14(a1)
    sw a0, 0x14(a2)
    lw a0, 0x4(s3)
L000E0820:
    addiu a1, a1, 0x18
    addiu a2, a2, 0x18
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L000E0830:
    sltu a0, a1, v1
    bnez a0, L000E07E4
    nop
    b L000E092C
    nop
L000E0844:
    daddu a3, v1, zero
    addu a0, a0, s1
    sll a2, a0, 3
    b L000E08A4
    subu t0, v1, a2
L000E0858:
    beql a3, zero, L000E0894
    lw a0, 0x4(s3)
    lw a0, 0x0(t0)
    sw a0, 0x0(a3)
    lwc1 $f3, 0x4(t0)
    lwc1 $f2, 0x8(t0)
    lwc1 $f1, 0xC(t0)
    lwc1 $f0, 0x10(t0)
    swc1 $f3, 0x4(a3)
    swc1 $f2, 0x8(a3)
    swc1 $f1, 0xC(a3)
    swc1 $f0, 0x10(a3)
    lw a0, 0x14(t0)
    sw a0, 0x14(a3)
    lw a0, 0x4(s3)
L000E0894:
    addiu t0, t0, 0x18
    addiu a3, a3, 0x18
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L000E08A4:
    sltu a0, t0, v1
    bnez a0, L000E0858
    nop
    subu a1, a1, s1
    sll a0, a1, 1
    addu a0, a0, a1
    sll a1, a0, 3
    subu a0, v1, a1
    sltu at, s0, a0
    bnel at, zero, L000E0920
    addu a1, s2, a1
    sltu at, s0, v1
    beqz at, L000E08E0
    nop
    addu s0, s0, a2
L000E08E0:
    addu a1, s2, a1
    b L000E0920
    nop
L000E08EC:
    addiu v1, v1, -0x18
    lw a0, 0x0(a1)
    sw a0, 0x0(v1)
    lwc1 $f3, 0x4(a1)
    lwc1 $f2, 0x8(a1)
    lwc1 $f1, 0xC(a1)
    lwc1 $f0, 0x10(a1)
    swc1 $f3, 0x4(v1)
    swc1 $f2, 0x8(v1)
    swc1 $f1, 0xC(v1)
    swc1 $f0, 0x10(v1)
    lw a0, 0x14(a1)
    sw a0, 0x14(v1)
L000E0920:
    sltu at, s2, a1
    bnel at, zero, L000E08EC
    addiu a1, a1, -0x18
L000E092C:
    b L000E0968
    nop
L000E0934:
    addiu s1, s1, -0x1
    sw v1, 0x0(s2)
    lwc1 $f3, 0x4(s0)
    lwc1 $f2, 0x8(s0)
    lwc1 $f1, 0xC(s0)
    lwc1 $f0, 0x10(s0)
    swc1 $f3, 0x4(s2)
    swc1 $f2, 0x8(s2)
    swc1 $f1, 0xC(s2)
    swc1 $f0, 0x10(s2)
    lw v1, 0x14(s0)
    sw v1, 0x14(s2)
    addiu s2, s2, 0x18
L000E0968:
    bnel s1, zero, L000E0934
    lw v1, 0x0(s0)
    b L000E0B88
    ld ra, 0x60(sp)
L000E0978:
    sw zero, 0x70(sp)
    sw zero, 0x74(sp)
    beqz s5, L000E0990
    sw zero, 0x78(sp)
    b L000E0998
    lui v0, 0xAAA
L000E0990:
    addiu s5, zero, 0x1
    lui v0, 0xAAA
L000E0998:
    b L000E09B4
    ori v0, v0, 0xAAAA
L000E09A0:
    ori at, at, 0x5555
    sltu at, s5, at
    beql at, zero, L000E09B4
    daddu s5, v0, zero
    sll s5, s5, 1
L000E09B4:
    sltu at, s5, a0
    bnel at, zero, L000E09A0
    lui at, 0x555
    sll v0, s5, 1
    addu v0, v0, s5
    jal func_000D6BD0
    sll a0, v0, 3
    daddu s4, v0, zero
    bnel s4, zero, L000E0A00
    lw a1, 0x4(s3)
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6D60
    jal func_0067B560
    nop
    lw a1, 0x4(s3)
L000E0A00:
    lw v1, 0x8(s3)
    sw s5, 0x70(sp)
    sll a0, a1, 1
    sw s4, 0x78(sp)
    addu a0, a0, a1
    sll a0, a0, 3
    b L000E0A6C
    addu a1, v1, a0
L000E0A20:
    beql s4, zero, L000E0A5C
    lw a0, 0x74(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s4)
    lwc1 $f3, 0x4(v1)
    lwc1 $f2, 0x8(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x10(v1)
    swc1 $f3, 0x4(s4)
    swc1 $f2, 0x8(s4)
    swc1 $f1, 0xC(s4)
    swc1 $f0, 0x10(s4)
    lw a0, 0x14(v1)
    sw a0, 0x14(s4)
    lw a0, 0x74(sp)
L000E0A5C:
    addiu v1, v1, 0x18
    addiu s4, s4, 0x18
    addiu a0, a0, 0x1
    sw a0, 0x74(sp)
L000E0A6C:
    sltu a0, v1, s2
    bnez a0, L000E0A20
    nop
    b L000E0ACC
    nop
L000E0A80:
    beql s4, zero, L000E0ABC
    lw a0, 0x74(sp)
    lw a0, 0x0(s0)
    sw a0, 0x0(s4)
    lwc1 $f3, 0x4(s0)
    lwc1 $f2, 0x8(s0)
    lwc1 $f1, 0xC(s0)
    lwc1 $f0, 0x10(s0)
    swc1 $f3, 0x4(s4)
    swc1 $f2, 0x8(s4)
    swc1 $f1, 0xC(s4)
    swc1 $f0, 0x10(s4)
    lw a0, 0x14(s0)
    sw a0, 0x14(s4)
    lw a0, 0x74(sp)
L000E0ABC:
    addiu s4, s4, 0x18
    addiu s1, s1, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x74(sp)
L000E0ACC:
    bnez s1, L000E0A80
    nop
    b L000E0B2C
    sltu a0, v1, a1
L000E0ADC:
    beql s4, zero, L000E0B18
    lw a0, 0x74(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s4)
    lwc1 $f3, 0x4(v1)
    lwc1 $f2, 0x8(v1)
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x10(v1)
    swc1 $f3, 0x4(s4)
    swc1 $f2, 0x8(s4)
    swc1 $f1, 0xC(s4)
    swc1 $f0, 0x10(s4)
    lw a0, 0x14(v1)
    sw a0, 0x14(s4)
    lw a0, 0x74(sp)
L000E0B18:
    addiu v1, v1, 0x18
    addiu s4, s4, 0x18
    addiu a0, a0, 0x1
    sw a0, 0x74(sp)
    sltu a0, v1, a1
L000E0B2C:
    bnez a0, L000E0ADC
    nop
    addiu v1, sp, 0x70
    beql v1, s3, L000E0B74
    lw a0, 0x78(sp)
    lw a2, 0x70(sp)
    lw v1, 0x0(s3)
    lw a1, 0x78(sp)
    lw a0, 0x74(sp)
    sw v1, 0x70(sp)
    sw a2, 0x0(s3)
    lw v1, 0x8(s3)
    sw v1, 0x78(sp)
    sw a1, 0x8(s3)
    lw v1, 0x4(s3)
    sw a0, 0x4(s3)
    sw v1, 0x74(sp)
    lw a0, 0x78(sp)
L000E0B74:
    beqz a0, L000E0B84
    sw zero, 0x74(sp)
    jal func_000D6BF0
    nop
L000E0B84:
    ld ra, 0x60(sp)
L000E0B88:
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
/* Vector24_InsertFill was func_000E06B0 (address 0x000E06B0); evidence: analysis/naming/names.csv */
