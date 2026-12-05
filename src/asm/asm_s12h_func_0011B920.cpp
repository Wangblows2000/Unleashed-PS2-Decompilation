/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00122A70(void);
extern "C" void func_00122C70(void);
extern "C" void func_00135B70(void);
extern "C" void func_00135D70(void);
extern "C" void func_0013EB80(void);
extern "C" void func_0014DF20(void);
extern "C" void func_001575E0(void);
extern "C" void func_001576B0(void);
extern "C" void func_00157770(void);
extern "C" void func_00157790(void);
#pragma schedule off
extern "C" asm void func_0011B920(void) {
    addiu sp, sp, -0x80
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    bltz a1, L0011B958
    sq s0, 0x0(sp)
    lw v0, 0x34(s3)
    addu v0, a1, v0
    jal func_00157790
    addiu a1, v0, -0x1
    b L0011B964
    daddu s0, v0, zero
L0011B958:
    jal func_00157770
    nop
    daddu s0, v0, zero
L0011B964:
    lw v1, 0x0(s0)
    lui v0, 0x800
    ori v0, v0, 0x4000
    beql v1, v0, L0011BA0C
    daddiu v0, zero, 0x1
    daddu a0, s3, zero
    jal func_00135D70
    daddu a1, s0, zero
    lui v1, 0x800
    sw v0, 0x64(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011B9A8
    sw a0, 0x60(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011B9A8:
    lui v0, 0x800
    jal func_0014DF20
    ori a0, v0, 0x4000
    daddu a2, v0, zero
    lui a1, 0x7B
    lw v0, 0x64(sp)
    daddu a0, s3, zero
    addiu a1, a1, -0x55C0
    jal func_00135B70
    addiu a3, v0, 0x1C
    lw v1, 0x60(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011BA0C
    daddu v0, zero, zero
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011BA08
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BA08:
    daddu v0, zero, zero
L0011BA0C:
    bnel v0, zero, L0011BA1C
    daddu a0, s3, zero
    b L0011BD30
    addiu v0, zero, -0x1
L0011BA1C:
    jal func_00157770
    addiu a1, zero, -0x2
    daddu s2, v0, zero
    daddu a0, s3, zero
    jal func_00157770
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    sw zero, 0x6C(sp)
    lui v0, 0x100
    ori a1, v0, 0x1
    sw a1, 0x68(sp)
    lw v0, 0x0(s2)
    bnel v0, a1, L0011BB94
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    lui v1, 0x800
    daddu v0, zero, zero
    lwc1 $f0, 0x48(a0)
    swc1 $f0, 0x6C(sp)
    lw a0, 0x44(a0)
    and v1, a0, v1
    beqz v1, L0011BA88
    sw a0, 0x68(sp)
    lw a0, 0x6C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0011BA88:
    lui v1, 0x800
    and v1, a1, v1
    beql v1, zero, L0011BAC4
    lw a2, 0x4(s0)
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011BAC0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BAC0:
    lw a2, 0x4(s0)
L0011BAC4:
    lwc1 $f0, 0x4(s1)
    lui v0, 0x800
    lwc1 $f1, 0x48(a2)
    lw a0, 0x44(a2)
    addiu a1, a2, 0x44
    swc1 $f0, 0x48(a2)
    lw v1, 0x0(s1)
    swc1 $f1, 0x78(sp)
    and v0, v1, v0
    beqz v0, L0011BB00
    sw v1, 0x44(a2)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011BB00:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011BB38
    daddu a0, s3, zero
    lw a0, 0x78(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011BB34
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BB34:
    daddu a0, s3, zero
L0011BB38:
    jal func_001575E0
    addiu a1, zero, 0x2
    daddu a0, s3, zero
    jal func_001576B0
    addiu a1, sp, 0x68
    lw v1, 0x68(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011BD30
    daddu v0, zero, zero
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011BB88
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BB88:
    daddu v0, zero, zero
    b L0011BD30
    nop
L0011BB94:
    daddu a1, s2, zero
    jal func_00122C70
    addiu a2, sp, 0x68
    beql v0, zero, L0011BC18
    lw a0, 0x80(s3)
    lw a0, 0x4(s0)
    daddu a1, s2, zero
    jal func_00122A70
    daddu a2, s1, zero
    daddu a0, s3, zero
    jal func_001575E0
    addiu a1, zero, 0x2
    daddu a0, s3, zero
    jal func_001576B0
    addiu a1, sp, 0x68
    lw v1, 0x68(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011BD30
    daddu v0, zero, zero
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011BC0C
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BC0C:
    daddu v0, zero, zero
    b L0011BD30
    nop
L0011BC18:
    lui a1, 0x7B
    addiu a1, a1, -0x5280
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x5C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011BC4C
    sw a0, 0x58(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011BC4C:
    lwc1 $f1, 0x44(s3)
    lw a0, 0x40(s3)
    lwc1 $f0, 0x5C(sp)
    lw v1, 0x58(sp)
    lui v0, 0x800
    swc1 $f1, 0x74(sp)
    swc1 $f0, 0x44(s3)
    and v0, v1, v0
    beqz v0, L0011BC84
    sw v1, 0x40(s3)
    lw v1, 0x44(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011BC84:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011BCBC
    lw v1, 0x58(sp)
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011BCB8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BCB8:
    lw v1, 0x58(sp)
L0011BCBC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011BCF4
    lw v1, 0x68(sp)
    lw a0, 0x5C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011BCF0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BCF0:
    lw v1, 0x68(sp)
L0011BCF4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011BD30
    addiu v0, zero, -0x1
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011BD2C
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011BD2C:
    addiu v0, zero, -0x1
L0011BD30:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

