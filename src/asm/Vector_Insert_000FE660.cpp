/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D26F0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000F98C0(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void Vector_Insert(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    beqz s1, L000FEA28
    daddu s0, a3, zero
    lui at, 0x1555
    ori at, at, 0x5556
    sltu at, s1, at
    beqz at, L000FE6D0
    nop
    lui v1, 0x1555
    lw a0, 0x4(s3)
    ori v1, v1, 0x5555
    subu v1, v1, s1
    sltu at, v1, a0
    beql at, zero, L000FE6F4
    lw a1, 0x4(s3)
L000FE6D0:
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x7170
    jal func_0067B560
    nop
    lw a1, 0x4(s3)
L000FE6F4:
    lw v1, 0x0(s3)
    addu a0, a1, s1
    sltu at, v1, a0
    bnel at, zero, L000FE884
    sw zero, 0xA0(sp)
    sll v1, a1, 1
    lw a0, 0x8(s3)
    addu a1, v1, a1
    sll a1, a1, 2
    addiu v1, zero, 0xC
    addu s4, a0, a1
    subu a0, s4, s2
    div a0, v1
    mflo s7
    sltu at, s7, s1
    beql at, zero, L000FE7B8
    sll v1, s1, 1
    b L000FE768
    daddu s5, s4, zero
L000FE740:
    beql s5, zero, L000FE758
    lw v1, 0x4(s3)
    daddu a0, s5, zero
    jal func_000F98C0
    daddu a1, s0, zero
    lw v1, 0x4(s3)
L000FE758:
    addiu s5, s5, 0xC
    addiu s1, s1, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L000FE768:
    sltu at, s7, s1
    bnez at, L000FE740
    nop
    b L000FE7A4
    daddu s6, s2, zero
L000FE77C:
    beql s5, zero, L000FE794
    lw v1, 0x4(s3)
    daddu a0, s5, zero
    jal func_000F98C0
    daddu a1, s6, zero
    lw v1, 0x4(s3)
L000FE794:
    addiu s6, s6, 0xC
    addiu s5, s5, 0xC
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L000FE7A4:
    sltu v1, s6, s4
    bnez v1, L000FE77C
    nop
    b L000FE858
    nop
L000FE7B8:
    daddu s5, s4, zero
    addu v1, v1, s1
    sll fp, v1, 2
    b L000FE7F4
    subu s6, s4, fp
L000FE7CC:
    beql s5, zero, L000FE7E4
    lw v1, 0x4(s3)
    daddu a0, s5, zero
    jal func_000F98C0
    daddu a1, s6, zero
    lw v1, 0x4(s3)
L000FE7E4:
    addiu s6, s6, 0xC
    addiu s5, s5, 0xC
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L000FE7F4:
    sltu v1, s6, s4
    bnez v1, L000FE7CC
    nop
    subu a0, s7, s1
    sll v1, a0, 1
    addu v1, v1, a0
    sll a0, v1, 2
    subu v1, s4, a0
    sltu at, s0, v1
    bnel at, zero, L000FE84C
    addu s3, s2, a0
    sltu at, s0, s4
    beqz at, L000FE830
    nop
    addu s0, s0, fp
L000FE830:
    addu s3, s2, a0
    b L000FE84C
    nop
L000FE83C:
    addiu s4, s4, -0xC
    daddu a0, s4, zero
    jal func_000FEAD0
    daddu a1, s3, zero
L000FE84C:
    sltu at, s2, s3
    bnel at, zero, L000FE83C
    addiu s3, s3, -0xC
L000FE858:
    b L000FE874
    nop
L000FE860:
    daddu a0, s2, zero
    jal func_000FEAD0
    daddu a1, s0, zero
    addiu s2, s2, 0xC
    addiu s1, s1, -0x1
L000FE874:
    bnez s1, L000FE860
    nop
    b L000FEA2C
    ld ra, 0x90(sp)
L000FE884:
    sw zero, 0xA4(sp)
    sw zero, 0xA8(sp)
    lw s5, 0x0(s3)
    beql s5, zero, L000FE898
    addiu s5, zero, 0x1
L000FE898:
    lui v0, 0x1555
    b L000FE8B8
    ori v0, v0, 0x5555
L000FE8A4:
    ori at, at, 0xAAAA
    sltu at, s5, at
    beql at, zero, L000FE8B8
    daddu s5, v0, zero
    sll s5, s5, 1
L000FE8B8:
    sltu at, s5, a0
    bnel at, zero, L000FE8A4
    lui at, 0xAAA
    sll v0, s5, 1
    addu v0, v0, s5
    jal func_000D6BD0
    sll a0, v0, 2
    daddu s4, v0, zero
    bnel s4, zero, L000FE904
    sw s5, 0xA0(sp)
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x7150
    jal func_0067B560
    nop
    sw s5, 0xA0(sp)
L000FE904:
    sw s4, 0xA8(sp)
    lw v1, 0x4(s3)
    lw s6, 0x8(s3)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    b L000FE94C
    addu s5, s6, v0
L000FE924:
    beql s4, zero, L000FE93C
    lw v0, 0xA4(sp)
    daddu a0, s4, zero
    jal func_000F98C0
    daddu a1, s6, zero
    lw v0, 0xA4(sp)
L000FE93C:
    addiu s6, s6, 0xC
    addiu s4, s4, 0xC
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L000FE94C:
    sltu v0, s6, s2
    bnez v0, L000FE924
    nop
    b L000FE988
    nop
L000FE960:
    beql s4, zero, L000FE978
    lw v0, 0xA4(sp)
    daddu a0, s4, zero
    jal func_000F98C0
    daddu a1, s0, zero
    lw v0, 0xA4(sp)
L000FE978:
    addiu s4, s4, 0xC
    addiu s1, s1, -0x1
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L000FE988:
    bnez s1, L000FE960
    nop
    b L000FE9C4
    sltu v0, s6, s5
L000FE998:
    beql s4, zero, L000FE9B0
    lw v0, 0xA4(sp)
    daddu a0, s4, zero
    jal func_000F98C0
    daddu a1, s6, zero
    lw v0, 0xA4(sp)
L000FE9B0:
    addiu s6, s6, 0xC
    addiu s4, s4, 0xC
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
    sltu v0, s6, s5
L000FE9C4:
    bnez v0, L000FE998
    nop
    addiu v0, sp, 0xA0
    beql v0, s3, L000FEA0C
    addiu a0, sp, 0xA0
    lw v1, 0xA0(sp)
    lw v0, 0x0(s3)
    sw v0, 0xA0(sp)
    sw v1, 0x0(s3)
    lw v1, 0xA8(sp)
    lw v0, 0x8(s3)
    sw v0, 0xA8(sp)
    sw v1, 0x8(s3)
    lw v1, 0xA4(sp)
    lw v0, 0x4(s3)
    sw v0, 0xA4(sp)
    sw v1, 0x4(s3)
    addiu a0, sp, 0xA0
L000FEA0C:
    jal func_000D26F0
    nop
    lw a0, 0xA8(sp)
    beqz a0, L000FEA28
    nop
    jal func_000D6BF0
    nop
L000FEA28:
    ld ra, 0x90(sp)
L000FEA2C:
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
/* Vector_Insert was func_000FE660 (address 0x000FE660); evidence: analysis/naming/names.csv */
