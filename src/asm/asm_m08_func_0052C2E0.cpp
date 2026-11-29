/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00522D90(void);
extern "C" void func_0052BAA0(void);
extern "C" void func_0052BEB0(void);
extern "C" void func_0052C140(void);
extern "C" void func_0052CD10(void);
extern "C" void func_0052F570(void);
extern "C" void func_00536420(void);
extern "C" void func_00536A60(void);
#pragma schedule off
extern "C" asm void func_0052C2E0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, zero, zero
    sq s5, 0x50(sp)
    daddu s6, a3, zero
    sq s4, 0x40(sp)
    daddu s5, a1, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    lui a0, 0x77
    sq s1, 0x10(sp)
    daddu s3, a2, zero
    addiu a0, a0, -0x7410
    jal func_0052BAA0
    sq s0, 0x0(sp)
    lui a1, 0x8A
    addiu a0, zero, 0x1
    jal func_00536A60
    addiu a1, a1, -0x3920
    lw s2, 0x8(s5)
    lui v1, 0x8A
    daddu a0, zero, zero
    sw zero, -0x377C(v1)
    lw v1, 0x4(s5)
    slt at, a0, v1
    beqz at, L0052C630
    nop
    lw v1, 0x10(s2)
L0052C35C:
    lui v0, 0x8A
    beqz s6, L0052C378
    sw v1, -0x3780(v0)
    sll v0, v1, 2
    addu v0, s6, v0
    lw s7, 0x0(v0)
    nop
L0052C378:
    lw a1, 0x0(s5)
    jal func_0052BEB0
    daddu a0, s7, zero
    bnez v0, L0052C5F0
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x3790(v0)
    lui a3, 0x8A
    lui a1, 0x8A
    lui a2, 0x8A
    sw a0, -0x378C(v1)
    lui v0, 0x8A
    lw t1, 0x18(s2)
    lui a0, 0x8A
    lw t0, -0x3788(v0)
    lui v1, 0x8A
    sw t1, -0x3790(a3)
    lw a3, 0x14(s4)
    lui v0, 0x8A
    lw v0, -0x36DC(v0)
    sll t1, t1, 3
    sw t0, -0x3784(a1)
    addu a1, a3, t1
    andi v0, v0, 0x2
    sw a1, -0x3774(a2)
    lw a1, 0x1C(s2)
    sw a1, -0x3788(a0)
    lw a0, 0x1C(s4)
    sll a1, a1, 3
    addu s1, a0, a1
    sw s1, -0x3770(v1)
    lw a0, 0x20(s2)
    lw v1, 0x24(s4)
    sll a0, a0, 3
    beqz v0, L0052C4C8
    addu s0, v1, a0
    lui v0, 0x8A
    lw v0, -0x370C(v0)
    beqz v0, L0052C448
    nop
    lui v0, 0x8A
    addiu a0, zero, 0x2
    lw v0, -0x36A8(v0)
    beq v0, a0, L0052C4A8
    nop
    jal func_00536420
    nop
    addiu v1, zero, 0x2
    lui v0, 0x8A
    b L0052C4A8
    sw v1, -0x36A8(v0)
L0052C448:
    lui v0, 0x8A
    lw v0, -0x3710(v0)
    beqz v0, L0052C480
    nop
    lui v0, 0x8A
    lw v0, -0x36A8(v0)
    beqz v0, L0052C4A8
    nop
    jal func_00536420
    daddu a0, zero, zero
    lui v0, 0x8A
    b L0052C4A8
    sw zero, -0x36A8(v0)
    nop
L0052C480:
    lui v0, 0x8A
    lw v0, -0x36A8(v0)
    addiu a0, zero, 0x1
    beq v0, a0, L0052C4A8
    nop
    jal func_00536420
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36A8(v0)
L0052C4A8:
    lw a3, 0x14(s2)
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_0052C140
    daddu a2, s3, zero
    b L0052C5F0
    nop
    nop
L0052C4C8:
    lui v0, 0x8A
    lui a0, 0x8A
    sw zero, -0x3758(v0)
    jal func_00522D90
    addiu a0, a0, -0x3790
    beqz v0, L0052C5F0
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x36C8(v0)
    lw a1, -0x36CC(v1)
    lui v0, 0x8A
    lw v0, -0x3968(v0)
    lui v1, 0x8A
    or a0, a1, a0
    beqz v0, L0052C518
    sw a0, -0x36CC(v1)
    lui a0, 0x77
    jal func_0052BAA0
    addiu a0, a0, -0x7410
L0052C518:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    addiu a0, zero, 0x2
    andi v1, v0, 0x1F
    beq v1, a0, L0052C5A0
    nop
    addiu v0, zero, 0x3
    beq v1, v0, L0052C588
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L0052C578
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L0052C568
    nop
    beqz v1, L0052C5B0
    nop
    b L0052C5B0
    nop
    nop
L0052C568:
    jal func_00536A60
    lw a1, -0x42E0(gp)
    b L0052C5B0
    nop
L0052C578:
    jal func_00536A60
    lw a1, -0x42E0(gp)
    b L0052C5B0
    nop
L0052C588:
    lw a1, -0x42E0(gp)
    jal func_00536A60
    daddu a0, v0, zero
    b L0052C5B0
    nop
    nop
L0052C5A0:
    lw a1, -0x42E0(gp)
    jal func_00536A60
    addiu a0, zero, 0x3
    nop
L0052C5B0:
    lw v1, 0x0(s1)
    lui v0, 0xFF
    and v0, v1, v0
    beqz v0, L0052C5E0
    nop
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_0052F570
    daddu a2, s3, zero
    addiu v1, zero, 0x1
    b L0052C5F0
    sw v1, -0x4250(gp)
L0052C5E0:
    daddu a0, s1, zero
    jal func_0052CD10
    daddu a1, s3, zero
    nop
L0052C5F0:
    lui v1, 0x8A
    lw v1, -0x3754(v1)
    bnez v1, L0052C618
    nop
    lui a0, 0x8A
    lui v1, 0x8A
    lw a0, -0x377C(a0)
    addiu s2, s2, 0x24
    addiu a0, a0, 0x1
    sw a0, -0x377C(v1)
L0052C618:
    lui v1, 0x8A
    lw a0, -0x377C(v1)
    lw v1, 0x4(s5)
    slt v1, a0, v1
    bnel v1, zero, L0052C35C
    lw v1, 0x10(s2)
L0052C630:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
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

