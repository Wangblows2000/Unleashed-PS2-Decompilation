/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00516560(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_0051E640(void);
extern "C" void func_00522D90(void);
extern "C" void func_0052BAA0(void);
extern "C" void func_0052BEB0(void);
extern "C" void func_0052C140(void);
extern "C" void func_0052CF60(void);
extern "C" void func_0052F940(void);
extern "C" void func_00536420(void);
extern "C" void func_00536A60(void);
#pragma schedule off
extern "C" asm void func_0052C660(void) {
    addiu sp, sp, -0x100
    lui v1, 0x8A
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, zero, zero
    sq s4, 0x40(sp)
    daddu s5, a3, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu a0, zero, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    lw s1, 0x8(a1)
    sw zero, -0x377C(v1)
    lw v1, 0x4(a1)
    slt at, a0, v1
    beqz at, L0052CA68
    daddu s3, a1, zero
    lw v1, 0x10(s1)
L0052C6B8:
    lui v0, 0x8A
    beqz s5, L0052C6D0
    sw v1, -0x3780(v0)
    sll v0, v1, 2
    addu v0, s5, v0
    lw s6, 0x0(v0)
L0052C6D0:
    lw a1, 0x0(s3)
    jal func_0052BEB0
    daddu a0, s6, zero
    bnez v0, L0052CA28
    nop
    lw v1, 0x14(s1)
    lui v0, 0x8A
    lw v0, -0x36FC(v0)
    sll v1, v1, 6
    beqz v0, L0052C790
    addu s0, s2, v1
    lui v0, 0x8A
    lw v0, -0x3700(v0)
    bnez v0, L0052C790
    nop
    lwc1 $f12, 0xC(s1)
    daddu a0, s1, zero
    jal func_00516560
    daddu a1, s0, zero
    addiu v1, zero, 0x20
    beq v0, v1, L0052C770
    nop
    addiu v1, zero, 0x22
    beq v0, v1, L0052C770
    nop
    addiu v1, zero, 0x4
    beq v0, v1, L0052C760
    nop
    addiu v1, zero, 0x10
    beq v0, v1, L0052C758
    nop
    b L0052C780
    nop
    nop
L0052C758:
    b L0052C788
    addiu v1, zero, -0x1
L0052C760:
    addiu a0, zero, 0x1
    lui v1, 0x8A
    b L0052C780
    sw a0, -0x36F8(v1)
L0052C770:
    addiu a0, zero, 0x1
    lui v1, 0x8A
    sw a0, -0x3700(v1)
    nop
L0052C780:
    addiu v1, zero, 0x1
    nop
L0052C788:
    bltz v1, L0052CA28
    nop
L0052C790:
    lui v0, 0x8A
    lw a0, -0x3790(v0)
    lui v1, 0x8A
    lui a3, 0x8A
    lui a1, 0x8A
    lui a2, 0x8A
    sw a0, -0x378C(v1)
    lui v0, 0x8A
    lw t1, 0x18(s1)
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
    lw a1, 0x1C(s1)
    sw a1, -0x3788(a0)
    lw a0, 0x1C(s4)
    sll a1, a1, 3
    addu a0, a0, a1
    beqz v0, L0052C8D0
    sw a0, -0x3770(v1)
    lui v0, 0x8A
    lw v0, -0x370C(v0)
    beqz v0, L0052C840
    nop
    lui v0, 0x8A
    addiu a0, zero, 0x2
    lw v0, -0x36A8(v0)
    beq v0, a0, L0052C8A0
    nop
    jal func_00536420
    nop
    addiu v1, zero, 0x2
    lui v0, 0x8A
    b L0052C8A0
    sw v1, -0x36A8(v0)
    nop
L0052C840:
    lui v0, 0x8A
    lw v0, -0x3710(v0)
    beqz v0, L0052C878
    nop
    lui v0, 0x8A
    lw v0, -0x36A8(v0)
    beqz v0, L0052C8A0
    nop
    jal func_00536420
    daddu a0, zero, zero
    lui v0, 0x8A
    b L0052C8A0
    sw zero, -0x36A8(v0)
    nop
L0052C878:
    lui v0, 0x8A
    lw v0, -0x36A8(v0)
    addiu a0, zero, 0x1
    beq v0, a0, L0052C8A0
    nop
    jal func_00536420
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36A8(v0)
L0052C8A0:
    lui v0, 0x8A
    lw a0, -0x3770(v0)
    daddu a2, s2, zero
    lw v1, 0x20(s1)
    lw a3, 0x14(s1)
    lw v0, 0x24(s4)
    sll v1, v1, 3
    jal func_0052C140
    addu a1, v0, v1
    b L0052CA28
    nop
    nop
L0052C8D0:
    lui v0, 0x8A
    lui a0, 0x8A
    sw zero, -0x3758(v0)
    jal func_00522D90
    addiu a0, a0, -0x3790
    beqz v0, L0052CA28
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x36C8(v0)
    lw a1, -0x36CC(v1)
    lui v0, 0x8A
    lw v0, -0x36EC(v0)
    lui v1, 0x8A
    or a0, a1, a0
    bnez v0, L0052C930
    sw a0, -0x36CC(v1)
    lui a1, 0x77
    addiu a0, sp, 0x80
    addiu a1, a1, -0x7410
    jal Matrix4_Multiply
    daddu a2, s0, zero
    jal func_0052BAA0
    addiu a0, sp, 0x80
L0052C930:
    lui a1, 0x8A
    addiu a0, sp, 0xC0
    addiu a1, a1, -0x3920
    jal Matrix4_Multiply
    daddu a2, s0, zero
    addiu a0, zero, 0x1
    jal func_00536A60
    addiu a1, sp, 0xC0
    lui v0, 0x8A
    addiu a1, zero, 0x2
    lw v0, -0x36C8(v0)
    andi v1, v0, 0x1F
    beq v1, a1, L0052C9D8
    nop
    addiu v0, zero, 0x3
    beq v1, v0, L0052C9C0
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L0052C9B0
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L0052C998
    nop
    b L0052C9E8
    nop
    nop
L0052C998:
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s0, zero
    b L0052C9E8
    nop
    nop
L0052C9B0:
    jal func_0051E640
    daddu a0, s0, zero
    b L0052C9E8
    nop
L0052C9C0:
    daddu a1, v0, zero
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s0, zero
    b L0052C9E8
    nop
L0052C9D8:
    daddu a0, s0, zero
    jal func_0051E640
    addiu a1, zero, 0x3
    nop
L0052C9E8:
    lui v0, 0x8A
    lw a0, -0x3770(v0)
    lw v1, 0x0(a0)
    lui v0, 0xFF
    and v0, v1, v0
    beqz v0, L0052CA20
    nop
    lw v1, 0x20(s1)
    lw v0, 0x24(s4)
    sll v1, v1, 3
    jal func_0052F940
    addu a1, v0, v1
    b L0052CA28
    nop
L0052CA20:
    jal func_0052CF60
    nop
L0052CA28:
    lui v1, 0x8A
    lw v1, -0x3754(v1)
    bnez v1, L0052CA50
    nop
    lui a0, 0x8A
    lui v1, 0x8A
    lw a0, -0x377C(a0)
    addiu s1, s1, 0x24
    addiu a0, a0, 0x1
    sw a0, -0x377C(v1)
L0052CA50:
    lui v1, 0x8A
    lw a0, -0x377C(v1)
    lw v1, 0x4(s3)
    slt v1, a0, v1
    bnel v1, zero, L0052C6B8
    lw v1, 0x10(s1)
L0052CA68:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

