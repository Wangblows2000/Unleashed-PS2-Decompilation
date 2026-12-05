/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000E65B0(void);
extern "C" void func_002C0660(void);
extern "C" void func_002C32D0(void);
extern "C" void func_002C3340(void);
extern "C" void func_002C3480(void);
extern "C" void func_002C37E0(void);
extern "C" void func_002C38B0(void);
extern "C" void func_002C3A50(void);
extern "C" void func_002C3A60(void);
extern "C" void func_002C3A80(void);
extern "C" void func_002C3BB0(void);
extern "C" void func_006819D8(void);
#pragma schedule off
extern "C" asm void func_002C4310(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x54(a0)
    beqz v0, L002C44D8
    daddu s2, a0, zero
    jal func_002C3480
    nop
    lw a0, 0x5C(s2)
    addiu v1, zero, 0x6
    beq a0, v1, L002C4428
    daddu s0, v0, zero
    addiu v1, zero, 0x7
    beql a0, v1, L002C435C
    lw t9, 0x8(s0)
    b L002C44D0
    nop
L002C435C:
    daddu a0, s0, zero
    lb a1, 0x20(s2)
    lw t9, 0x78(t9)
    jalr ra, t9
    addiu a2, zero, 0x2
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_002C3340
    nop
    lw a1, 0x48(s2)
    lw v1, 0x4C(s2)
    subu a0, a1, v0
    div a0, v1
    mflo v1
    bltzl v1, L002C43B0
    addu s1, v0, v1
    addiu v1, zero, -0x1
    addu s1, v0, v1
L002C43B0:
    slt at, a1, s1
    bnez at, L002C43E4
    nop
    addiu v0, zero, 0x1
    daddu s1, a1, zero
    beqz s0, L002C43E0
    sw v0, 0x58(s2)
    lw t9, 0x8(s0)
    lb a1, 0x20(s2)
    lw t9, 0x54(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002C43E0:
    sw zero, 0x5C(s2)
L002C43E4:
    bnel s1, zero, L002C43F4
    daddu a0, s1, zero
    addiu s1, s1, 0x1
    daddu a0, s1, zero
L002C43F4:
    jal func_002C32D0
    nop
    lw t9, 0x8(s0)
    daddu a0, s0, zero
    lb a1, 0x20(s2)
    daddu a2, v0, zero
    lw t9, 0x60(t9)
    jalr ra, t9
    addiu a3, zero, 0x2
    lw v1, 0x4C(s2)
    addiu v1, v1, -0x1
    b L002C44D0
    sw v1, 0x4C(s2)
L002C4428:
    lw t9, 0x8(s0)
    daddu a0, s0, zero
    lb a1, 0x20(s2)
    lw t9, 0x78(t9)
    jalr ra, t9
    addiu a2, zero, 0x2
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_002C3340
    nop
    lw a1, 0x48(s2)
    lw v1, 0x4C(s2)
    subu a0, a1, v0
    div a0, v1
    mflo v1
    bgtzl v1, L002C4480
    addu a0, v0, v1
    addiu v1, zero, 0x1
    addu a0, v0, v1
L002C4480:
    slt v0, a0, a1
    bnez v0, L002C4494
    nop
    daddu a0, a1, zero
    sw zero, 0x54(s2)
L002C4494:
    bnez a0, L002C44A0
    nop
    addiu a0, a0, 0x1
L002C44A0:
    jal func_002C32D0
    nop
    lw t9, 0x8(s0)
    daddu a0, s0, zero
    lb a1, 0x20(s2)
    daddu a2, v0, zero
    lw t9, 0x60(t9)
    jalr ra, t9
    addiu a3, zero, 0x2
    lw v1, 0x4C(s2)
    addiu v1, v1, -0x1
    sw v1, 0x4C(s2)
L002C44D0:
    b L002C4A08
    ld ra, 0x30(sp)
L002C44D8:
    lw v0, 0x2C(s2)
    beql v0, zero, L002C44F0
    lw v1, 0x24(s2)
    sw v0, 0x28(s2)
    sw zero, 0x2C(s2)
    lw v1, 0x24(s2)
L002C44F0:
    andi v0, v1, 0x10
    beql v0, zero, L002C4514
    daddu a0, s2, zero
    ori v1, v1, 0x20
    addiu v0, zero, -0x11
    and v0, v1, v0
    sw v1, 0x24(s2)
    sw v0, 0x24(s2)
    daddu a0, s2, zero
L002C4514:
    jal func_002C3480
    nop
    lw a0, 0x28(s2)
    addiu v1, zero, 0x5
    beq a0, v1, L002C47E8
    daddu s1, v0, zero
    addiu v1, zero, 0x4
    beql a0, v1, L002C46F8
    lw v1, 0x24(s2)
    addiu v1, zero, 0x3
    beql a0, v1, L002C46B0
    lw v1, 0x24(s2)
    addiu v1, zero, 0x2
    beql a0, v1, L002C45E8
    lw v1, 0x24(s2)
    addiu v1, zero, 0x1
    beql a0, v1, L002C4564
    lw v1, 0x24(s2)
    b L002C48F4
    lw v1, 0x24(s2)
L002C4564:
    andi v1, v1, 0x20
    bnez v1, L002C48F0
    nop
    lb v0, 0x154(s2)
    beql v0, zero, L002C45B0
    lb v0, 0x174(s2)
    addiu a0, s2, 0x194
    jal func_006819D8
    addiu a1, s2, 0x154
    jal func_002C3A60
    daddu a0, s2, zero
    lw v1, 0x24(s2)
    andi v1, v1, 0x40
    beql v1, zero, L002C45D8
    lw a0, 0x24(s2)
    jal func_002C37E0
    daddu a0, s2, zero
    b L002C45D4
    nop
L002C45B0:
    beql v0, zero, L002C45CC
    daddu a0, s2, zero
    addiu a0, s2, 0x194
    jal func_006819D8
    addiu a1, s2, 0x174
    b L002C45D4
    nop
L002C45CC:
    jal func_002C3A50
    nop
L002C45D4:
    lw a0, 0x24(s2)
L002C45D8:
    addiu v1, zero, -0x41
    and v1, a0, v1
    b L002C48F0
    sw v1, 0x24(s2)
L002C45E8:
    andi v1, v1, 0x500
    bnez v1, L002C4650
    nop
    jal func_000E65B0
    addiu a0, gp, -0x5364
    daddu a0, v0, zero
    jal func_002C0660
    addiu a1, zero, 0x12
    addiu v1, zero, 0x1
    bne v0, v1, L002C4650
    nop
    lw a0, 0x14C(s2)
    addiu v1, a0, -0x1
    bgtz a0, L002C4650
    sw v1, 0x14C(s2)
    beql s1, zero, L002C4644
    daddu a0, s2, zero
    lw t9, 0x8(s1)
    lb a1, 0x20(s2)
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a0, s1, zero
    daddu a0, s2, zero
L002C4644:
    addiu a1, zero, 0x3
    jal func_002C38B0
    daddu a2, zero, zero
L002C4650:
    beqz s1, L002C48F0
    nop
    lw t9, 0x8(s1)
    lb a1, 0x20(s2)
    lw t9, 0x6C(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x8(s1)
    lb a1, 0x20(s2)
    lw t9, 0x70(t9)
    jalr ra, t9
    daddu a0, s1, zero
    beqz v0, L002C48F0
    nop
    daddu a0, s2, zero
    jal func_002C3A80
    addiu a1, zero, 0x1
    lw t9, 0x8(s1)
    lb a1, 0x20(s2)
    lw t9, 0x74(t9)
    jalr ra, t9
    daddu a0, s1, zero
    b L002C48F0
    nop
L002C46B0:
    andi v1, v1, 0x100
    bnez v1, L002C48F0
    nop
    beqz s1, L002C48F0
    nop
    lw t9, 0x8(s1)
    lb a1, 0x20(s2)
    lw t9, 0x24(t9)
    jalr ra, t9
    daddu a0, s1, zero
    beqz v0, L002C48F0
    nop
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_002C38B0
    daddu a2, zero, zero
    b L002C48F0
    nop
L002C46F8:
    andi v1, v1, 0x100
    bnez v1, L002C48F0
    nop
    lw t9, 0x8(s1)
    daddu a0, s1, zero
    lb a1, 0x20(s2)
    lw t9, 0x78(t9)
    jalr ra, t9
    addiu a2, zero, 0x2
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_002C3340
    nop
    lw a1, 0x34(s2)
    lw v1, 0x38(s2)
    subu a0, a1, v0
    div a0, v1
    mflo v1
    bgtzl v1, L002C475C
    addu s0, v0, v1
    daddu v1, zero, zero
    addu s0, v0, v1
L002C475C:
    slt v0, s0, a1
    bnez v0, L002C47A4
    nop
    lw v0, 0x40(s2)
    beqz v0, L002C4794
    daddu s0, a1, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x3
    jal func_002C38B0
    daddu a2, zero, zero
    jal func_002C3BB0
    daddu a0, s2, zero
    b L002C47A4
    sw zero, 0x40(s2)
L002C4794:
    daddu a0, s2, zero
    addiu a1, zero, 0x3
    jal func_002C38B0
    daddu a2, zero, zero
L002C47A4:
    bnel s0, zero, L002C47B4
    daddu a0, s0, zero
    addiu s0, s0, 0x1
    daddu a0, s0, zero
L002C47B4:
    jal func_002C32D0
    nop
    lw t9, 0x8(s1)
    daddu a0, s1, zero
    lb a1, 0x20(s2)
    daddu a2, v0, zero
    lw t9, 0x60(t9)
    jalr ra, t9
    addiu a3, zero, 0x2
    lw v1, 0x38(s2)
    addiu v1, v1, -0x1
    b L002C48F0
    sw v1, 0x38(s2)
L002C47E8:
    lw v1, 0x24(s2)
    andi v1, v1, 0x100
    bnez v1, L002C48F0
    nop
    lw t9, 0x8(s1)
    daddu a0, s1, zero
    lb a1, 0x20(s2)
    lw t9, 0x78(t9)
    jalr ra, t9
    addiu a2, zero, 0x2
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_002C3340
    nop
    lw a1, 0x34(s2)
    lw v1, 0x38(s2)
    subu a0, a1, v0
    div a0, v1
    mflo v1
    bltzl v1, L002C4850
    addu s0, v0, v1
    daddu v1, zero, zero
    addu s0, v0, v1
L002C4850:
    slt at, a1, s0
    bnez at, L002C48B0
    nop
    lw v0, 0x40(s2)
    beqz v0, L002C4888
    daddu s0, a1, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x3
    jal func_002C38B0
    daddu a2, zero, zero
    jal func_002C3BB0
    daddu a0, s2, zero
    b L002C48B0
    sw zero, 0x40(s2)
L002C4888:
    beql a1, zero, L002C48A8
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x3
    jal func_002C38B0
    daddu a2, zero, zero
    b L002C48B0
    nop
L002C48A8:
    jal func_002C3A80
    daddu a1, zero, zero
L002C48B0:
    bnel s0, zero, L002C48C0
    daddu a0, s0, zero
    addiu s0, s0, 0x1
    daddu a0, s0, zero
L002C48C0:
    jal func_002C32D0
    nop
    lw t9, 0x8(s1)
    daddu a0, s1, zero
    lb a1, 0x20(s2)
    daddu a2, v0, zero
    lw t9, 0x60(t9)
    jalr ra, t9
    addiu a3, zero, 0x2
    lw v1, 0x38(s2)
    addiu v1, v1, -0x1
    sw v1, 0x38(s2)
L002C48F0:
    lw v1, 0x24(s2)
L002C48F4:
    andi v1, v1, 0x100
    bnez v1, L002C49E8
    nop
    lw a0, 0x28(s2)
    addiu v1, zero, 0x8
    beq a0, v1, L002C49E8
    nop
    daddu s0, zero, zero
    sll v1, s0, 2
L002C4918:
    addu a3, s2, v1
    lw v1, 0x68(a3)
    beqz v1, L002C49D8
    addiu a2, a3, 0x68
    lw v1, 0xE8(a3)
    addiu v0, zero, 0x4
    addiu v1, v1, -0x1
    sw v1, 0xE8(a3)
    lw a0, 0xC8(a3)
    lw v1, 0x128(a3)
    addu v1, a0, v1
    sw v1, 0xC8(a3)
    lw v1, 0x0(a2)
    bne v1, v0, L002C4974
    addiu a1, a3, 0xC8
    lw v1, 0xA8(a3)
    lw v0, 0x0(a1)
    slt at, v1, v0
    beql at, zero, L002C4994
    lw a0, 0x0(a1)
    sw v1, 0x0(a1)
    b L002C4990
    sw zero, 0x0(a2)
L002C4974:
    lw v1, 0xA8(a3)
    lw v0, 0x0(a1)
    slt at, v0, v1
    beqz at, L002C4990
    nop
    sw v1, 0x0(a1)
    sw zero, 0x0(a2)
L002C4990:
    lw a0, 0x0(a1)
L002C4994:
    mtc1 zero, $f1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    c.eq.s $f1, $f0
    bc1f L002C49B4
    nop
    addiu a0, a0, 0x1
L002C49B4:
    jal func_002C32D0
    nop
    lw t9, 0x8(s1)
    daddu a0, s1, zero
    lb a1, 0x20(s2)
    daddu a2, v0, zero
    lw t9, 0x60(t9)
    jalr ra, t9
    daddu a3, s0, zero
L002C49D8:
    addiu s0, s0, 0x1
    slti v1, s0, 0x8
    bnel v1, zero, L002C4918
    sll v1, s0, 2
L002C49E8:
    beqz s1, L002C4A04
    nop
    lw t9, 0x8(s1)
    lb a1, 0x20(s2)
    lw t9, 0x6C(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002C4A04:
    ld ra, 0x30(sp)
L002C4A08:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

