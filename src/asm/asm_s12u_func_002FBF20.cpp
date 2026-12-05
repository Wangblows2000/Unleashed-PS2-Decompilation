/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_002FC670(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002FBF20(void) {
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
    beqz s2, L002FC40C
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L002FBF84
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L002FBFA8
    lw a1, 0x4(s4)
L002FBF84:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F30
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L002FBFA8:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L002FC23C
    sw zero, 0x80(sp)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L002FBFDC
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L002FBFDC:
    sltu at, a2, s2
    beql at, zero, L002FC090
    sll a1, s2, 3
    b L002FC02C
    daddu a3, s5, zero
L002FBFF0:
    beql a3, zero, L002FC01C
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L002FC018
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FC018:
    lw v1, 0x4(s4)
L002FC01C:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FC02C:
    sltu at, a2, s2
    bnez at, L002FBFF0
    nop
    b L002FC07C
    daddu a1, s3, zero
L002FC040:
    beql a3, zero, L002FC06C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L002FC068
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FC068:
    lw v1, 0x4(s4)
L002FC06C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FC07C:
    sltu v1, a1, s5
    bnez v1, L002FC040
    nop
    b L002FC1A4
    nop
L002FC090:
    daddu a3, s5, zero
    b L002FC0D8
    subu t0, s5, a1
L002FC09C:
    beql a3, zero, L002FC0C8
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L002FC0C4
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FC0C4:
    lw v1, 0x4(s4)
L002FC0C8:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FC0D8:
    sltu v1, t0, s5
    bnez v1, L002FC09C
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L002FC198
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L002FC10C
    nop
    addu s1, s1, a1
L002FC10C:
    addu s6, s3, a0
    b L002FC198
    nop
L002FC118:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L002FC198
    nop
    beql s0, zero, L002FC14C
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L002FC14C:
    beql s4, zero, L002FC198
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FC194
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FC194
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002FC194:
    sw s0, 0x4(s5)
L002FC198:
    sltu at, s3, s6
    bnel at, zero, L002FC118
    addiu s6, s6, -0x8
L002FC1A4:
    b L002FC22C
    nop
L002FC1AC:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L002FC228
    addiu s3, s3, 0x8
    beql s0, zero, L002FC1D8
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L002FC1D8:
    beql s4, zero, L002FC224
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FC220
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L002FC220
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002FC220:
    sw s0, 0x4(s3)
L002FC224:
    addiu s3, s3, 0x8
L002FC228:
    addiu s2, s2, -0x1
L002FC22C:
    bnel s2, zero, L002FC1AC
    lw v1, 0x0(s1)
    b L002FC410
    ld ra, 0x70(sp)
L002FC23C:
    sw zero, 0x84(sp)
    sw zero, 0x88(sp)
    lw s5, 0x0(s4)
    beql s5, zero, L002FC250
    addiu s5, zero, 0x1
L002FC250:
    lui v0, 0x1FFF
    b L002FC270
    ori v0, v0, 0xFFFF
L002FC25C:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L002FC270
    daddu s5, v0, zero
    sll s5, s5, 1
L002FC270:
    sltu at, s5, a0
    bnel at, zero, L002FC25C
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L002FC2B4
    sw s5, 0x80(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F50
    jal func_0067B560
    nop
    sw s5, 0x80(sp)
L002FC2B4:
    sw s0, 0x88(sp)
    lw v0, 0x4(s4)
    lw v1, 0x8(s4)
    sll v0, v0, 3
    b L002FC308
    addu v0, v1, v0
L002FC2CC:
    beql s0, zero, L002FC2F8
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002FC2F4
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FC2F4:
    lw a0, 0x84(sp)
L002FC2F8:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L002FC308:
    sltu a0, v1, s3
    bnez a0, L002FC2CC
    nop
    b L002FC358
    nop
L002FC31C:
    beql s0, zero, L002FC348
    lw a0, 0x84(sp)
    lw a0, 0x0(s1)
    sw a0, 0x0(s0)
    lw a1, 0x4(s1)
    beqz a1, L002FC344
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FC344:
    lw a0, 0x84(sp)
L002FC348:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L002FC358:
    bnez s2, L002FC31C
    nop
    b L002FC3A8
    sltu a0, v1, v0
L002FC368:
    beql s0, zero, L002FC394
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002FC390
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002FC390:
    lw a0, 0x84(sp)
L002FC394:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
    sltu a0, v1, v0
L002FC3A8:
    bnez a0, L002FC368
    nop
    addiu v0, sp, 0x80
    beql v0, s4, L002FC3F0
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
L002FC3F0:
    jal func_002FC670
    nop
    lw a0, 0x88(sp)
    beqz a0, L002FC40C
    nop
    jal func_000D6BF0
    nop
L002FC40C:
    ld ra, 0x70(sp)
L002FC410:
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

