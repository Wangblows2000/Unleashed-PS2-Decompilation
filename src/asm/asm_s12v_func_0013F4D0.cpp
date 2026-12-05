/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0011C860(void);
extern "C" void func_00135B70(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_0013F4D0(void) {
    addiu sp, sp, -0xA0
    addiu v0, zero, 0x2
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x78(a0)
    lw s5, 0x24(a0)
    bne v1, v0, L0013F52C
    daddu s0, a2, zero
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4410
    b L0013F9C4
    daddu v0, zero, zero
L0013F52C:
    bnel v1, zero, L0013F54C
    lw a1, 0x30(s3)
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43F0
    b L0013F9C4
    daddu v0, zero, zero
L0013F54C:
    lw v1, 0x34(s3)
    lw a0, 0x68(s3)
    lw v0, 0x64(s3)
    bne v0, a0, L0013F598
    subu s7, a1, v1
    sll s1, a0, 1
    sll v0, a0, 2
    addu v1, s1, a0
    addu v0, v0, s1
    sll v1, v1, 2
    sll v0, v0, 2
    addu v1, v1, a0
    addu v0, v0, s1
    lw a0, 0x60(s3)
    sll a1, v1, 2
    jal func_0011C860
    sll a2, v0, 2
    sw v0, 0x60(s3)
    sw s1, 0x68(s3)
L0013F598:
    lw a1, 0x64(s3)
    lui v0, 0x800
    ori v1, v0, 0x400
    sw s4, 0x94(sp)
    and v0, v1, v0
    sw v1, 0x90(sp)
    sll a0, a1, 1
    lw v1, 0x60(s3)
    addu a0, a0, a1
    sll a0, a0, 2
    addu a0, a0, a1
    sll a0, a0, 2
    addu a1, v1, a0
    sw a1, 0x78(s3)
    lw v1, 0x38(s4)
    sw v1, 0x0(a1)
    lw v1, 0x3C(s4)
    sw v1, 0x4(a1)
    lwc1 $f1, 0x40(s4)
    lwc1 $f0, 0x44(s4)
    swc1 $f1, 0x8(a1)
    swc1 $f0, 0xC(a1)
    lwc1 $f1, 0x48(s4)
    lwc1 $f0, 0x4C(s4)
    swc1 $f1, 0x10(a1)
    swc1 $f0, 0x14(a1)
    lw v1, 0x50(s4)
    sw v1, 0x18(a1)
    lw v1, 0x54(s4)
    sw v1, 0x1C(a1)
    lw v1, 0x58(s4)
    sw v1, 0x20(a1)
    lw v1, 0x5C(s4)
    sw v1, 0x24(a1)
    lw v1, 0x60(s4)
    sw v1, 0x28(a1)
    lw v1, 0x64(s4)
    sw v1, 0x2C(a1)
    lh a0, 0x68(s4)
    lh v1, 0x6A(s4)
    sh a0, 0x30(a1)
    sh v1, 0x32(a1)
    lw v1, 0x64(s3)
    addiu v1, v1, 0x1
    sw v1, 0x64(s3)
    lw s6, 0x34(s3)
    lw v1, 0x30(s3)
    sw v1, 0x34(s3)
    lw v1, 0x78(s3)
    beqz v0, L0013F670
    sw s0, 0x24(v1)
    lw v0, 0x4(s4)
    addiu v0, v0, 0x1
    sw v0, 0x4(s4)
L0013F670:
    lw a1, 0x78(s3)
    lwc1 $f0, 0x94(sp)
    lw a0, 0x90(sp)
    lui v0, 0x800
    lw v1, 0x90(sp)
    sw a0, 0x10(a1)
    and v0, v1, v0
    beqz v0, L0013F6B8
    swc1 $f0, 0x14(a1)
    lw a0, 0x94(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0013F6B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F6B8:
    lw v1, 0x30(s4)
    daddu s2, zero, zero
    lw v0, 0x78(s3)
    b L0013F760
    sh v1, 0x30(v0)
L0013F6CC:
    lw v1, 0x70(s3)
    lw a0, 0x6C(s4)
    addiu a1, v0, -0x1
    lw v0, 0x74(s3)
    sll a1, a1, 4
    sltu at, v1, v0
    bnez at, L0013F710
    addu s1, a0, a1
    sll s0, v1, 1
    beql s0, zero, L0013F6F8
    addiu s0, zero, 0x4
L0013F6F8:
    lw a0, 0x6C(s3)
    sll a1, v0, 4
    jal func_0013EAE0
    sll a2, s0, 4
    sw v0, 0x6C(s3)
    sw s0, 0x74(s3)
L0013F710:
    lw v1, 0x70(s3)
    addiu v0, v1, 0x1
    sw v0, 0x70(s3)
    sll v1, v1, 4
    lw v0, 0x6C(s3)
    addu v1, v0, v1
    beql v1, zero, L0013F754
    lw v0, 0x70(s4)
    lw v0, 0x0(s1)
    sw v0, 0x0(v1)
    lw v0, 0x4(s1)
    sw v0, 0x4(v1)
    lw v0, 0x8(s1)
    sw v0, 0x8(v1)
    lw v0, 0xC(s1)
    sw v0, 0xC(v1)
    lw v0, 0x70(s4)
L0013F754:
    addiu s2, s2, 0x1
    addiu v0, v0, -0x1
    sw v0, 0x70(s4)
L0013F760:
    lw v0, 0x50(s4)
    slt v0, s2, v0
    bnel v0, zero, L0013F6CC
    lw v0, 0x70(s4)
    b L0013F874
    daddu s0, zero, zero
L0013F778:
    sll a2, s0, 3
    lw a1, 0x20(s4)
    lui v0, 0x800
    lw v1, 0x18(s3)
    addu a0, a0, s0
    addu a2, a1, a2
    sll a0, a0, 3
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a2)
    swc1 $f1, 0x9C(sp)
    swc1 $f0, 0x4(a1)
    lw v1, 0x0(a2)
    and v0, v1, v0
    beqz v0, L0013F7CC
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F7CC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0013F804
    lw a1, 0x20(s4)
    lw a0, 0x9C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0013F800
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F800:
    lw a1, 0x20(s4)
L0013F804:
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, -0x51B0(gp)
    swc1 $f1, 0x98(sp)
    and v0, v1, v0
    beqz v0, L0013F83C
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F83C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0013F874
    addiu s0, s0, 0x1
    lw a0, 0x98(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0013F870
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F870:
    addiu s0, s0, 0x1
L0013F874:
    slt v0, s0, s5
    bnel v0, zero, L0013F778
    lw a0, 0x34(s3)
    b L0013F97C
    lw v0, 0x30(s4)
L0013F888:
    lw v1, 0x28(s3)
    sll a1, v0, 3
    lw a0, 0x2C(s4)
    lw v0, 0x2C(s3)
    sltu at, v1, v0
    bnez at, L0013F8C8
    addu s1, a0, a1
    sll s0, v1, 1
    beql s0, zero, L0013F8B0
    addiu s0, zero, 0x4
L0013F8B0:
    lw a0, 0x24(s3)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x24(s3)
    sw s0, 0x2C(s3)
L0013F8C8:
    lw v1, 0x28(s3)
    addiu v0, v1, 0x1
    sw v0, 0x28(s3)
    sll v1, v1, 3
    lw v0, 0x24(s3)
    addu a0, v0, v1
    beql a0, zero, L0013F920
    lw v0, 0x30(s4)
    lw v1, 0x0(s1)
    lui v0, 0x800
    sw v1, 0x0(a0)
    lwc1 $f0, 0x4(s1)
    swc1 $f0, 0x4(a0)
    lw v1, 0x0(a0)
    and v0, v1, v0
    beqz v0, L0013F91C
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013F91C:
    lw v0, 0x30(s4)
L0013F920:
    addiu v0, v0, -0x1
    sw v0, 0x30(s4)
    sll v1, v0, 3
    lw v0, 0x2C(s4)
    addu a0, v0, v1
    beqz a0, L0013F978
    nop
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013F978
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013F978
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013F978:
    lw v0, 0x30(s4)
L0013F97C:
    bnel v0, zero, L0013F888
    addiu v0, v0, -0x1
    lw a1, 0x78(s3)
    addiu v0, zero, 0x1
    lw a0, 0x28(s3)
    lhu v1, 0x30(a1)
    subu v1, a0, v1
    sh v1, 0x32(a1)
    lw v1, 0x34(s3)
    addu v1, v1, s5
    sw v1, 0x30(s3)
    lw v1, 0x78(s3)
    sw s7, 0x20(v1)
    lw a0, 0x34(s3)
    lw v1, 0x78(s3)
    subu a0, a0, s6
    sw a0, 0x1C(v1)
    sw zero, 0x78(s4)
L0013F9C4:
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
    addiu sp, sp, 0xA0
}
#pragma schedule on

