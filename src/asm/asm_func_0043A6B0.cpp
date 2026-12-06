/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void CTextureSwap_Construct(void);
extern "C" void func_00509500(void);
extern "C" void func_005096A0(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0043A6B0(void) {
    addiu sp, sp, -0x330
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x320(sp)
    lw v1, 0x320(sp)
    lbu a0, 0xC(v1)
    andi v1, a0, 0xFF
    beqz v1, L0043B188
    nop
    lw v1, 0x320(sp)
    lw a0, 0x8(v1)
    lui v1, 0x81
    lw v1, 0x5CA0(v1)
    beq a0, v1, L0043B188
    nop
    lui a2, 0x76
    addiu a2, a2, 0x4E70
    addiu a3, sp, 0x90
    addiu a0, zero, 0x50
L0043A718:
    lw a1, 0x0(a2)
    lw v1, 0x4(a2)
    addiu a2, a2, 0x8
    addiu a0, a0, -0x1
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu a3, a3, 0x8
    bgtz a0, L0043A718
    nop
    lw v1, 0x320(sp)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x90(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0x94(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0xA4(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0xA8(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0xB8(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0xBC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0xCC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0xD0(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0xE0(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0xE4(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0xF4(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0xF8(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x108(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x10C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x11C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x120(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x130(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0x134(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x144(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0x148(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x158(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x15C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x16C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x170(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x180(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0x184(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x194(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0x198(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1A8(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1AC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1BC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1C0(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x1D0(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1D4(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1E4(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1E8(sp)
    lw v1, 0x320(sp)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x1F8(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1FC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x20C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x210(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x220(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x224(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x234(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x238(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x248(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x24C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x25C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x260(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x270(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x274(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x284(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x288(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x298(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x29C(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4400
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2AC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2B0(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2C0(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2C4(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2D4(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2D8(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2E8(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2EC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x10(v1)
    lui v1, 0x4440
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x2FC(sp)
    lw v1, 0x320(sp)
    lwc1 $f1, 0x14(v1)
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f1, $f0, $f1
    lui v1, 0x4380
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x300(sp)
    lw v1, 0x320(sp)
    lbu v1, 0xC(v1)
    andi v1, v1, 0xFF
    beqz v1, L0043B188
    nop
    lw v1, 0x320(sp)
    lw a0, 0x8(v1)
    lui v1, 0x81
    lw v1, 0x5CA0(v1)
    beq a0, v1, L0043B188
    nop
    daddu s1, zero, zero
    b L0043AFE4
    nop
L0043AEF4:
    daddu s0, zero, zero
    b L0043AFD4
    nop
L0043AF00:
    sll v0, s1, 2
    addu v0, v0, s1
    sll v0, v0, 4
    addu v1, v0, sp
    sll v0, s0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, v1
    lwc1 $f0, 0x90(v0)
    swc1 $f0, 0x318(sp)
    lwc1 $f1, 0x318(sp)
    lwc1 $f0, -0x7EFC(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x318(sp)
    lwc1 $f0, 0x318(sp)
    swc1 $f0, 0x31C(sp)
    lwc1 $f0, 0x31C(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v0, v0, 4
    addu v1, v0, sp
    sll v0, s0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, v1
    swc1 $f0, 0x90(v0)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v0, v0, 4
    addu v1, v0, sp
    sll v0, s0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, v1
    lwc1 $f0, 0x94(v0)
    swc1 $f0, 0x310(sp)
    lwc1 $f1, 0x310(sp)
    lwc1 $f0, -0x7E60(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x310(sp)
    lwc1 $f0, 0x310(sp)
    swc1 $f0, 0x314(sp)
    lwc1 $f0, 0x314(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v0, v0, 4
    addu v1, v0, sp
    sll v0, s0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, v1
    swc1 $f0, 0x94(v0)
    addiu s0, s0, 0x1
L0043AFD4:
    slti v0, s0, 0x4
    bnez v0, L0043AF00
    nop
    addiu s1, s1, 0x1
L0043AFE4:
    slti v0, s1, 0x8
    bnez v0, L0043AEF4
    nop
    addiu a0, zero, 0x1
    jal func_00525660
    nop
    addiu a0, zero, 0x1
    daddu a1, zero, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0x1
    jal func_00525710
    nop
    lw v0, -0x4368(gp)
    bnez v0, L0043B070
    nop
    lb v0, -0x5310(gp)
    bnez v0, L0043B064
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    jal CTextureSwap_Construct
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    lui a1, 0x51
    addiu a1, a1, -0x6E40
    lui a2, 0x89
    addiu a2, a2, 0x79C0
    jal func_00539F80
    nop
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L0043B064:
    lui s4, 0x87
    addiu s4, s4, 0x7240
    sw s4, -0x4368(gp)
L0043B070:
    lw s6, -0x4368(gp)
    lw v0, 0x320(sp)
    daddu a0, s6, zero
    addiu a1, v0, 0x8
    jal func_005096A0
    nop
    daddu s7, v0, zero
    daddu s2, zero, zero
    b L0043B17C
    nop
L0043B098:
    lw v0, -0x4368(gp)
    bnez v0, L0043B0F4
    nop
    lb v0, -0x5310(gp)
    bnez v0, L0043B0E8
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    jal CTextureSwap_Construct
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    lui a1, 0x51
    addiu a1, a1, -0x6E40
    lui a2, 0x89
    addiu a2, a2, 0x79C0
    jal func_00539F80
    nop
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L0043B0E8:
    lui s3, 0x87
    addiu s3, s3, 0x7240
    sw s3, -0x4368(gp)
L0043B0F4:
    lw s5, -0x4368(gp)
    lw v0, 0x320(sp)
    daddu a0, s5, zero
    addiu a1, v0, 0x8
    daddu a2, s2, zero
    jal func_00509500
    nop
    daddu a0, s7, zero
    daddu a1, s2, zero
    jal func_005256E0
    nop
    daddu v1, v0, zero
    addiu a0, zero, 0x2
    daddu a1, zero, zero
    jal func_00525760
    nop
    daddu v1, v0, zero
    sll v1, s2, 2
    addu a0, v1, s2
    sll v1, a0, 4
    addu a2, v1, sp
    lui a3, 0xBF80
    mtc1 a3, $f12
    addiu a0, zero, 0x1
    addiu a1, a2, 0x90
    addiu a2, zero, 0x4
    jal func_00525A30
    nop
    daddu a3, v0, zero
    jal func_00525EC0
    nop
    daddu v1, v0, zero
    addiu a0, s2, 0x1
    daddu s2, a0, zero
L0043B17C:
    slti v1, s2, 0x8
    bnez v1, L0043B098
    nop
L0043B188:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x330
    jr ra
    nop
}
#pragma schedule on

