/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_00214280(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00213C50(void) {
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
    beqz s2, L0021413C
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L00213CB4
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L00213CD8
    lw a1, 0x4(s4)
L00213CB4:
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x50B0
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L00213CD8:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L00213F6C
    sw zero, 0x80(sp)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L00213D0C
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L00213D0C:
    sltu at, a2, s2
    beql at, zero, L00213DC0
    sll a1, s2, 3
    b L00213D5C
    daddu a3, s5, zero
L00213D20:
    beql a3, zero, L00213D4C
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L00213D48
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00213D48:
    lw v1, 0x4(s4)
L00213D4C:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00213D5C:
    sltu at, a2, s2
    bnez at, L00213D20
    nop
    b L00213DAC
    daddu a1, s3, zero
L00213D70:
    beql a3, zero, L00213D9C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L00213D98
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00213D98:
    lw v1, 0x4(s4)
L00213D9C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00213DAC:
    sltu v1, a1, s5
    bnez v1, L00213D70
    nop
    b L00213ED4
    nop
L00213DC0:
    daddu a3, s5, zero
    b L00213E08
    subu t0, s5, a1
L00213DCC:
    beql a3, zero, L00213DF8
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L00213DF4
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00213DF4:
    lw v1, 0x4(s4)
L00213DF8:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00213E08:
    sltu v1, t0, s5
    bnez v1, L00213DCC
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L00213EC8
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L00213E3C
    nop
    addu s1, s1, a1
L00213E3C:
    addu s6, s3, a0
    b L00213EC8
    nop
L00213E48:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L00213EC8
    nop
    beql s0, zero, L00213E7C
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L00213E7C:
    beql s4, zero, L00213EC8
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00213EC4
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00213EC4
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00213EC4:
    sw s0, 0x4(s5)
L00213EC8:
    sltu at, s3, s6
    bnel at, zero, L00213E48
    addiu s6, s6, -0x8
L00213ED4:
    b L00213F5C
    nop
L00213EDC:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L00213F58
    addiu s3, s3, 0x8
    beql s0, zero, L00213F08
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L00213F08:
    beql s4, zero, L00213F54
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00213F50
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00213F50
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00213F50:
    sw s0, 0x4(s3)
L00213F54:
    addiu s3, s3, 0x8
L00213F58:
    addiu s2, s2, -0x1
L00213F5C:
    bnel s2, zero, L00213EDC
    lw v1, 0x0(s1)
    b L00214140
    ld ra, 0x70(sp)
L00213F6C:
    sw zero, 0x84(sp)
    sw zero, 0x88(sp)
    lw s5, 0x0(s4)
    beql s5, zero, L00213F80
    addiu s5, zero, 0x1
L00213F80:
    lui v0, 0x1FFF
    b L00213FA0
    ori v0, v0, 0xFFFF
L00213F8C:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L00213FA0
    daddu s5, v0, zero
    sll s5, s5, 1
L00213FA0:
    sltu at, s5, a0
    bnel at, zero, L00213F8C
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L00213FE4
    sw s5, 0x80(sp)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x5170
    jal func_0067B560
    nop
    sw s5, 0x80(sp)
L00213FE4:
    sw s0, 0x88(sp)
    lw v0, 0x4(s4)
    lw v1, 0x8(s4)
    sll v0, v0, 3
    b L00214038
    addu v0, v1, v0
L00213FFC:
    beql s0, zero, L00214028
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L00214024
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00214024:
    lw a0, 0x84(sp)
L00214028:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L00214038:
    sltu a0, v1, s3
    bnez a0, L00213FFC
    nop
    b L00214088
    nop
L0021404C:
    beql s0, zero, L00214078
    lw a0, 0x84(sp)
    lw a0, 0x0(s1)
    sw a0, 0x0(s0)
    lw a1, 0x4(s1)
    beqz a1, L00214074
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00214074:
    lw a0, 0x84(sp)
L00214078:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L00214088:
    bnez s2, L0021404C
    nop
    b L002140D8
    sltu a0, v1, v0
L00214098:
    beql s0, zero, L002140C4
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L002140C0
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L002140C0:
    lw a0, 0x84(sp)
L002140C4:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
    sltu a0, v1, v0
L002140D8:
    bnez a0, L00214098
    nop
    addiu v0, sp, 0x80
    beql v0, s4, L00214120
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
L00214120:
    jal func_00214280
    nop
    lw a0, 0x88(sp)
    beqz a0, L0021413C
    nop
    jal func_000D6BF0
    nop
L0021413C:
    ld ra, 0x70(sp)
L00214140:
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

