/* ASM FALLBACK: 4 C attempts did not reproduce the original (best 285/321 words; field copy load order) */
#include "common.h"
extern "C" void func_00135B70(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_0013EFC0(void) {
    addiu sp, sp, -0x80
    addiu v0, zero, 0x1
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x78(a0)
    bne v1, v0, L0013F00C
    daddu s3, a1, zero
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4470
    b L0013F4A0
    daddu v0, zero, zero
L0013F00C:
    addiu v0, zero, 0x2
    bnel v1, v0, L0013F030
    lui v0, 0x100
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4440
    b L0013F4A0
    daddu v0, zero, zero
L0013F030:
    lw v1, 0x30(s3)
    ori v0, v0, 0x1
    lw a0, 0x78(s3)
    sw v0, 0x70(sp)
    lw v0, 0x34(s3)
    subu s0, v1, v0
    lw v0, 0x0(a0)
    sw v0, 0x38(s4)
    lw v0, 0x4(a0)
    sw v0, 0x3C(s4)
    lwc1 $f1, 0x8(a0)
    lwc1 $f0, 0xC(a0)
    swc1 $f1, 0x40(s4)
    swc1 $f0, 0x44(s4)
    lwc1 $f1, 0x10(a0)
    lwc1 $f0, 0x14(a0)
    swc1 $f1, 0x48(s4)
    swc1 $f0, 0x4C(s4)
    lw v0, 0x18(a0)
    sw v0, 0x50(s4)
    lw v0, 0x1C(a0)
    sw v0, 0x54(s4)
    lw v0, 0x20(a0)
    sw v0, 0x58(s4)
    lw v0, 0x24(a0)
    sw v0, 0x5C(s4)
    lw v0, 0x28(a0)
    sw v0, 0x60(s4)
    lw v0, 0x2C(a0)
    sw v0, 0x64(s4)
    lh v1, 0x30(a0)
    lh v0, 0x32(a0)
    sh v1, 0x68(s4)
    sh v0, 0x6A(s4)
    lw v0, 0x28(s4)
    sltu at, v0, s0
    beqz at, L0013F0EC
    sw zero, 0x74(sp)
    beql s0, zero, L0013F0D4
    addiu s1, zero, 0x4
    daddu s1, s0, zero
L0013F0D4:
    lw a0, 0x20(s4)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s1, 3
    sw v0, 0x20(s4)
    sw s1, 0x28(s4)
L0013F0EC:
    lw v0, 0x24(s4)
    sltu at, v0, s0
    beql at, zero, L0013F1B8
    daddu s1, s0, zero
    lw a1, 0x70(sp)
    b L0013F150
    lui a0, 0x800
L0013F108:
    sll v1, v1, 3
    addu v1, v0, v1
    beql v1, zero, L0013F148
    lw v0, 0x24(s4)
    lwc1 $f0, 0x74(sp)
    sw a1, 0x0(v1)
    swc1 $f0, 0x4(v1)
    lw v0, 0x0(v1)
    and v0, v0, a0
    beqz v0, L0013F144
    nop
    lw v1, 0x4(v1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F144:
    lw v0, 0x24(s4)
L0013F148:
    addiu v0, v0, 0x1
    sw v0, 0x24(s4)
L0013F150:
    lw v1, 0x24(s4)
    sltu v0, v1, s0
    bnel v0, zero, L0013F108
    lw v0, 0x20(s4)
    b L0013F1D0
    lw v1, 0x70(sp)
L0013F168:
    sll v1, s1, 3
    addu a0, v0, v1
    beql a0, zero, L0013F1B8
    addiu s1, s1, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013F1B4
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013F1B4
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F1B4:
    addiu s1, s1, 0x1
L0013F1B8:
    lw v0, 0x24(s4)
    sltu v0, s1, v0
    bnel v0, zero, L0013F168
    lw v0, 0x20(s4)
    sw s0, 0x24(s4)
    lw v1, 0x70(sp)
L0013F1D0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013F31C
    daddu s1, zero, zero
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0013F204
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F204:
    daddu s1, zero, zero
    b L0013F31C
    nop
L0013F210:
    sll a0, s1, 3
    lw a1, 0x18(s3)
    lui v0, 0x800
    lw v1, 0x20(s4)
    addu a2, a2, s1
    sll a2, a2, 3
    addu a2, a1, a2
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a2)
    swc1 $f1, 0x7C(sp)
    swc1 $f0, 0x4(a1)
    lw v1, 0x0(a2)
    and v0, v1, v0
    beqz v0, L0013F264
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F264:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0013F29C
    lw a0, 0x34(s3)
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0013F298
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F298:
    lw a0, 0x34(s3)
L0013F29C:
    lwc1 $f0, -0x51AC(gp)
    lw v1, 0x18(s3)
    lui v0, 0x800
    addu a0, a0, s1
    sll a0, a0, 3
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, -0x51B0(gp)
    swc1 $f1, 0x78(sp)
    and v0, v1, v0
    beqz v0, L0013F2E4
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F2E4:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0013F31C
    addiu s1, s1, 0x1
    lw a0, 0x78(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0013F318
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F318:
    addiu s1, s1, 0x1
L0013F31C:
    slt v0, s1, s0
    bnel v0, zero, L0013F210
    lw a2, 0x34(s3)
    lw v0, 0x78(s3)
    lhu s5, 0x32(v0)
    lhu v0, 0x30(v0)
    b L0013F3D4
    addiu s2, v0, -0x1
L0013F33C:
    lw v1, 0x30(s4)
    sll a1, v0, 3
    lw a0, 0x24(s3)
    lw v0, 0x34(s4)
    sltu at, v1, v0
    bnez at, L0013F37C
    addu s1, a0, a1
    sll s0, v1, 1
    beql s0, zero, L0013F364
    addiu s0, zero, 0x4
L0013F364:
    lw a0, 0x2C(s4)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x2C(s4)
    sw s0, 0x34(s4)
L0013F37C:
    lw v1, 0x30(s4)
    addiu v0, v1, 0x1
    sw v0, 0x30(s4)
    sll v1, v1, 3
    lw v0, 0x2C(s4)
    addu a0, v0, v1
    beql a0, zero, L0013F3D4
    addiu s2, s2, -0x1
    lw v1, 0x0(s1)
    lui v0, 0x800
    sw v1, 0x0(a0)
    lwc1 $f0, 0x4(s1)
    swc1 $f0, 0x4(a0)
    lw v1, 0x0(a0)
    and v0, v1, v0
    beqz v0, L0013F3D0
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F3D0:
    addiu s2, s2, -0x1
L0013F3D4:
    bgezl s2, L0013F33C
    addu v0, s5, s2
    lw v0, -0x51B0(gp)
    daddu s1, zero, zero
    sw v0, 0x48(s4)
    lwc1 $f0, -0x51AC(gp)
    b L0013F488
    swc1 $f0, 0x4C(s4)
L0013F3F4:
    lw v1, 0x70(s4)
    lw a0, 0x6C(s3)
    addiu a1, v0, -0x1
    lw v0, 0x74(s4)
    sll a1, a1, 4
    sltu at, v1, v0
    bnez at, L0013F438
    addu s0, a0, a1
    sll s2, v1, 1
    beql s2, zero, L0013F420
    addiu s2, zero, 0x4
L0013F420:
    lw a0, 0x6C(s4)
    sll a1, v0, 4
    jal func_0013EAE0
    sll a2, s2, 4
    sw v0, 0x6C(s4)
    sw s2, 0x74(s4)
L0013F438:
    lw v1, 0x70(s4)
    addiu v0, v1, 0x1
    sw v0, 0x70(s4)
    sll v1, v1, 4
    lw v0, 0x6C(s4)
    addu v1, v0, v1
    beql v1, zero, L0013F47C
    lw v0, 0x70(s3)
    lw v0, 0x0(s0)
    sw v0, 0x0(v1)
    lw v0, 0x4(s0)
    sw v0, 0x4(v1)
    lw v0, 0x8(s0)
    sw v0, 0x8(v1)
    lw v0, 0xC(s0)
    sw v0, 0xC(v1)
    lw v0, 0x70(s3)
L0013F47C:
    addiu s1, s1, 0x1
    addiu v0, v0, -0x1
    sw v0, 0x70(s3)
L0013F488:
    lw v0, 0x50(s4)
    slt v0, s1, v0
    bnel v0, zero, L0013F3F4
    lw v0, 0x70(s3)
    addiu v0, zero, 0x1
    sw v0, 0x78(s4)
L0013F4A0:
    ld ra, 0x60(sp)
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

