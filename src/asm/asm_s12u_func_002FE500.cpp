/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_002FF210(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002FE500(void) {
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
    beqz s2, L002FE9EC
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L002FE564
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L002FE588
    lw a1, 0x4(s4)
L002FE564:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x2100
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L002FE588:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L002FE81C
    sw zero, 0x80(sp)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L002FE5BC
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L002FE5BC:
    sltu at, a2, s2
    beql at, zero, L002FE670
    sll a1, s2, 3
    b L002FE60C
    daddu a3, s5, zero
L002FE5D0:
    beql a3, zero, L002FE5FC
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L002FE5F8
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FE5F8:
    lw v1, 0x4(s4)
L002FE5FC:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FE60C:
    sltu at, a2, s2
    bnez at, L002FE5D0
    nop
    b L002FE65C
    daddu a1, s3, zero
L002FE620:
    beql a3, zero, L002FE64C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L002FE648
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FE648:
    lw v1, 0x4(s4)
L002FE64C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FE65C:
    sltu v1, a1, s5
    bnez v1, L002FE620
    nop
    b L002FE784
    nop
L002FE670:
    daddu a3, s5, zero
    b L002FE6B8
    subu t0, s5, a1
L002FE67C:
    beql a3, zero, L002FE6A8
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L002FE6A4
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FE6A4:
    lw v1, 0x4(s4)
L002FE6A8:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FE6B8:
    sltu v1, t0, s5
    bnez v1, L002FE67C
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L002FE778
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L002FE6EC
    nop
    addu s1, s1, a1
L002FE6EC:
    addu s6, s3, a0
    b L002FE778
    nop
L002FE6F8:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L002FE778
    nop
    beql s0, zero, L002FE72C
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L002FE72C:
    beql s4, zero, L002FE778
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FE774
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FE774
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002FE774:
    sw s0, 0x4(s5)
L002FE778:
    sltu at, s3, s6
    bnel at, zero, L002FE6F8
    addiu s6, s6, -0x8
L002FE784:
    b L002FE80C
    nop
L002FE78C:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L002FE808
    addiu s3, s3, 0x8
    beql s0, zero, L002FE7B8
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L002FE7B8:
    beql s4, zero, L002FE804
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FE800
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FE800
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002FE800:
    sw s0, 0x4(s3)
L002FE804:
    addiu s3, s3, 0x8
L002FE808:
    addiu s2, s2, -0x1
L002FE80C:
    bnel s2, zero, L002FE78C
    lw v1, 0x0(s1)
    b L002FE9F0
    ld ra, 0x70(sp)
L002FE81C:
    sw zero, 0x84(sp)
    sw zero, 0x88(sp)
    lw s5, 0x0(s4)
    beql s5, zero, L002FE830
    addiu s5, zero, 0x1
L002FE830:
    lui v0, 0x1FFF
    b L002FE850
    ori v0, v0, 0xFFFF
L002FE83C:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L002FE850
    daddu s5, v0, zero
    sll s5, s5, 1
L002FE850:
    sltu at, s5, a0
    bnel at, zero, L002FE83C
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L002FE894
    sw s5, 0x80(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x2140
    jal func_0067B560
    nop
    sw s5, 0x80(sp)
L002FE894:
    sw s0, 0x88(sp)
    lw v0, 0x4(s4)
    lw v1, 0x8(s4)
    sll v0, v0, 3
    b L002FE8E8
    addu v0, v1, v0
L002FE8AC:
    beql s0, zero, L002FE8D8
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002FE8D4
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FE8D4:
    lw a0, 0x84(sp)
L002FE8D8:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L002FE8E8:
    sltu a0, v1, s3
    bnez a0, L002FE8AC
    nop
    b L002FE938
    nop
L002FE8FC:
    beql s0, zero, L002FE928
    lw a0, 0x84(sp)
    lw a0, 0x0(s1)
    sw a0, 0x0(s0)
    lw a1, 0x4(s1)
    beqz a1, L002FE924
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FE924:
    lw a0, 0x84(sp)
L002FE928:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L002FE938:
    bnez s2, L002FE8FC
    nop
    b L002FE988
    sltu a0, v1, v0
L002FE948:
    beql s0, zero, L002FE974
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002FE970
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FE970:
    lw a0, 0x84(sp)
L002FE974:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
    sltu a0, v1, v0
L002FE988:
    bnez a0, L002FE948
    nop
    addiu v0, sp, 0x80
    beql v0, s4, L002FE9D0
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
L002FE9D0:
    jal func_002FF210
    nop
    lw a0, 0x88(sp)
    beqz a0, L002FE9EC
    nop
    jal func_000D6BF0
    nop
L002FE9EC:
    ld ra, 0x70(sp)
L002FE9F0:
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

