/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_00235550(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002369C0(void) {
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
    beqz s2, L00236EAC
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L00236A24
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L00236A48
    lw a1, 0x4(s4)
L00236A24:
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x7180
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L00236A48:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L00236CDC
    sw zero, 0x80(sp)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L00236A7C
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L00236A7C:
    sltu at, a2, s2
    beql at, zero, L00236B30
    sll a1, s2, 3
    b L00236ACC
    daddu a3, s5, zero
L00236A90:
    beql a3, zero, L00236ABC
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L00236AB8
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00236AB8:
    lw v1, 0x4(s4)
L00236ABC:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00236ACC:
    sltu at, a2, s2
    bnez at, L00236A90
    nop
    b L00236B1C
    daddu a1, s3, zero
L00236AE0:
    beql a3, zero, L00236B0C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L00236B08
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00236B08:
    lw v1, 0x4(s4)
L00236B0C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00236B1C:
    sltu v1, a1, s5
    bnez v1, L00236AE0
    nop
    b L00236C44
    nop
L00236B30:
    daddu a3, s5, zero
    b L00236B78
    subu t0, s5, a1
L00236B3C:
    beql a3, zero, L00236B68
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L00236B64
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00236B64:
    lw v1, 0x4(s4)
L00236B68:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00236B78:
    sltu v1, t0, s5
    bnez v1, L00236B3C
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L00236C38
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L00236BAC
    nop
    addu s1, s1, a1
L00236BAC:
    addu s6, s3, a0
    b L00236C38
    nop
L00236BB8:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L00236C38
    nop
    beql s0, zero, L00236BEC
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L00236BEC:
    beql s4, zero, L00236C38
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236C34
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236C34
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00236C34:
    sw s0, 0x4(s5)
L00236C38:
    sltu at, s3, s6
    bnel at, zero, L00236BB8
    addiu s6, s6, -0x8
L00236C44:
    b L00236CCC
    nop
L00236C4C:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L00236CC8
    addiu s3, s3, 0x8
    beql s0, zero, L00236C78
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L00236C78:
    beql s4, zero, L00236CC4
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236CC0
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236CC0
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00236CC0:
    sw s0, 0x4(s3)
L00236CC4:
    addiu s3, s3, 0x8
L00236CC8:
    addiu s2, s2, -0x1
L00236CCC:
    bnel s2, zero, L00236C4C
    lw v1, 0x0(s1)
    b L00236EB0
    ld ra, 0x70(sp)
L00236CDC:
    sw zero, 0x84(sp)
    sw zero, 0x88(sp)
    lw s5, 0x0(s4)
    beql s5, zero, L00236CF0
    addiu s5, zero, 0x1
L00236CF0:
    lui v0, 0x1FFF
    b L00236D10
    ori v0, v0, 0xFFFF
L00236CFC:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L00236D10
    daddu s5, v0, zero
    sll s5, s5, 1
L00236D10:
    sltu at, s5, a0
    bnel at, zero, L00236CFC
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L00236D54
    sw s5, 0x80(sp)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x71E0
    jal func_0067B560
    nop
    sw s5, 0x80(sp)
L00236D54:
    sw s0, 0x88(sp)
    lw v0, 0x4(s4)
    lw v1, 0x8(s4)
    sll v0, v0, 3
    b L00236DA8
    addu v0, v1, v0
L00236D6C:
    beql s0, zero, L00236D98
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L00236D94
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00236D94:
    lw a0, 0x84(sp)
L00236D98:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L00236DA8:
    sltu a0, v1, s3
    bnez a0, L00236D6C
    nop
    b L00236DF8
    nop
L00236DBC:
    beql s0, zero, L00236DE8
    lw a0, 0x84(sp)
    lw a0, 0x0(s1)
    sw a0, 0x0(s0)
    lw a1, 0x4(s1)
    beqz a1, L00236DE4
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00236DE4:
    lw a0, 0x84(sp)
L00236DE8:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L00236DF8:
    bnez s2, L00236DBC
    nop
    b L00236E48
    sltu a0, v1, v0
L00236E08:
    beql s0, zero, L00236E34
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L00236E30
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00236E30:
    lw a0, 0x84(sp)
L00236E34:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
    sltu a0, v1, v0
L00236E48:
    bnez a0, L00236E08
    nop
    addiu v0, sp, 0x80
    beql v0, s4, L00236E90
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
L00236E90:
    jal func_00235550
    nop
    lw a0, 0x88(sp)
    beqz a0, L00236EAC
    nop
    jal func_000D6BF0
    nop
L00236EAC:
    ld ra, 0x70(sp)
L00236EB0:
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

