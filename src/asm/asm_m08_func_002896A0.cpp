/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00289B00(void);
extern "C" void func_0028D560(void);
extern "C" void func_0028D5D0(void);
extern "C" void func_0028F690(void);
extern "C" void func_0028F6B0(void);
extern "C" void func_0028F6D0(void);
extern "C" void func_0028F7D0(void);
extern "C" void func_0028F7E0(void);
#pragma schedule off
extern "C" asm void func_002896A0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0xA0(sp)
    mtc1 zero, $f0
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, a3, zero
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, t0, zero
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    daddu s2, t1, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f21, $f12
    c.lt.s $f21, $f0
    bc1f L00289700
    swc1 $f20, 0x0(sp)
    mov.s $f21, $f0
L00289700:
    lwc1 $f0, 0xC(s5)
    lw v0, 0x3C(s5)
    daddu s1, zero, zero
    bne v0, s3, L00289720
    sub.s $f20, $f21, $f0
    lw v0, 0x40(s5)
    beq v0, s6, L00289728
    nop
L00289720:
    b L0028974C
    ori s1, s1, 0x2
L00289728:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f20
    bc1fl L00289750
    addiu a0, sp, 0xCC
    lw v0, 0x38(s5)
    bnez v0, L0028974C
    nop
    ori s1, s1, 0x1
L0028974C:
    addiu a0, sp, 0xCC
L00289750:
    addiu a1, sp, 0xC8
    jal func_0028F690
    sw zero, 0x38(s5)
    lwc1 $f2, 0xCC(sp)
    lwc1 $f0, 0x18(s5)
    c.eq.s $f2, $f0
    bc1fl L00289788
    swc1 $f2, 0x18(s5)
    lwc1 $f1, 0x1C(s5)
    lwc1 $f0, 0xC8(sp)
    c.eq.s $f0, $f1
    bc1tl L002897A4
    addiu a0, sp, 0xCC
    swc1 $f2, 0x18(s5)
L00289788:
    ori v1, s1, 0x8
    lwc1 $f0, 0xC8(sp)
    addiu v0, zero, -0x2
    and v0, v1, v0
    ori s1, v0, 0x2
    swc1 $f0, 0x1C(s5)
    addiu a0, sp, 0xCC
L002897A4:
    jal func_0028F6B0
    addiu a1, sp, 0xC8
    lwc1 $f2, 0xCC(sp)
    lwc1 $f0, 0x20(s5)
    c.eq.s $f2, $f0
    bc1fl L002897D8
    swc1 $f2, 0x20(s5)
    lwc1 $f1, 0x24(s5)
    lwc1 $f0, 0xC8(sp)
    c.eq.s $f0, $f1
    bc1t L002897F0
    nop
    swc1 $f2, 0x20(s5)
L002897D8:
    ori v1, s1, 0x8
    lwc1 $f0, 0xC8(sp)
    addiu v0, zero, -0x2
    and v0, v1, v0
    ori s1, v0, 0x2
    swc1 $f0, 0x24(s5)
L002897F0:
    jal func_0028F7D0
    nop
    jal func_0028F7E0
    swc1 $f0, 0xCC(sp)
    swc1 $f0, 0xC8(sp)
    lwc1 $f2, 0xCC(sp)
    lwc1 $f1, 0x30(s5)
    c.eq.s $f2, $f1
    bc1fl L0028982C
    swc1 $f2, 0x30(s5)
    lwc1 $f1, 0x34(s5)
    c.eq.s $f0, $f1
    bc1tl L00289848
    addiu a0, sp, 0xC4
    swc1 $f2, 0x30(s5)
L0028982C:
    ori v1, s1, 0x8
    lwc1 $f0, 0xC8(sp)
    addiu v0, zero, -0x2
    and v0, v1, v0
    ori s1, v0, 0x2
    swc1 $f0, 0x34(s5)
    addiu a0, sp, 0xC4
L00289848:
    jal func_0028F6D0
    addiu a1, sp, 0xC0
    lwc1 $f2, 0xC4(sp)
    lwc1 $f0, 0x28(s5)
    c.eq.s $f2, $f0
    bc1fl L0028987C
    swc1 $f2, 0x28(s5)
    lwc1 $f1, 0x2C(s5)
    lwc1 $f0, 0xC0(sp)
    c.eq.s $f0, $f1
    bc1tl L00289898
    lw v1, 0x14(s5)
    swc1 $f2, 0x28(s5)
L0028987C:
    ori a0, s1, 0x8
    lwc1 $f0, 0xC0(sp)
    addiu v1, zero, -0x2
    and v1, a0, v1
    ori s1, v1, 0x2
    swc1 $f0, 0x2C(s5)
    lw v1, 0x14(s5)
L00289898:
    bnel v1, s2, L002898BC
    ori s1, s1, 0x4
    beql s2, zero, L002898C0
    lwc1 $f1, 0x10(s5)
    lw v1, 0x7C(s2)
    andi v1, v1, 0x8000
    beqz v1, L002898BC
    nop
    ori s1, s1, 0x4
L002898BC:
    lwc1 $f1, 0x10(s5)
L002898C0:
    mtc1 zero, $f0
    nop
    mul.s $f1, $f20, $f1
    c.lt.s $f1, $f0
    bc1f L002898DC
    nop
    ori s1, s1, 0x2
L002898DC:
    mtc1 zero, $f0
    swc1 $f21, 0xC(s5)
    sw s3, 0x3C(s5)
    c.eq.s $f0, $f20
    bc1t L002898F8
    sw s6, 0x40(s5)
    swc1 $f20, 0x10(s5)
L002898F8:
    andi v1, s1, 0x4
    bnez v1, L00289930
    sw s2, 0x14(s5)
    andi v1, s1, 0x1
    bnel v1, zero, L00289A74
    ld ra, 0xA0(sp)
    andi v1, s1, 0x2
    bnel v1, zero, L00289934
    sw zero, 0xB0(sp)
    lw v1, 0x8(s5)
    beqz v1, L00289930
    nop
    b L00289A70
    nop
L00289930:
    sw zero, 0xB0(sp)
L00289934:
    beql s2, zero, L00289950
    addiu v1, zero, 0x1
    lw v0, 0x7C(s2)
    daddu a0, s2, zero
    jal func_0028D560
    sw v0, 0xB0(sp)
    addiu v1, zero, 0x1
L00289950:
    beqz s3, L002899F0
    sw v1, 0x8(s5)
    b L002899D8
    daddu s0, zero, zero
L00289960:
    beql fp, zero, L00289980
    daddu a3, zero, zero
    lw v0, 0x4(fp)
    sll v1, s0, 2
    addu v0, v0, v1
    b L00289980
    lw a3, 0x0(v0)
    daddu a3, zero, zero
L00289980:
    lw a0, 0x4(s5)
    sll s7, s0, 4
    lw a1, 0x28(s4)
    sll v1, s0, 3
    lw v0, 0x4(s3)
    mov.s $f12, $f21
    addu a0, a0, s7
    daddu t0, s6, zero
    addu a1, a1, s7
    daddu t1, s2, zero
    addu a2, v0, v1
    daddu t2, s4, zero
    mov.s $f13, $f20
    jal func_00289B00
    daddu t3, s1, zero
    lw v1, 0x4(s5)
    addu v1, v1, s7
    lw v1, 0x8(v1)
    bnel v1, zero, L002899D8
    addiu s0, s0, 0x1
    sw zero, 0x8(s5)
    addiu s0, s0, 0x1
L002899D8:
    lw v1, 0x24(s4)
    slt v1, s0, v1
    bnez v1, L00289960
    nop
    b L00289A5C
    nop
L002899F0:
    b L00289A4C
    daddu s0, zero, zero
    lw v1, 0x4(s5)
L002899FC:
    sll s3, s0, 4
    lw v0, 0x28(s4)
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, s6, zero
    mov.s $f12, $f21
    addu a0, v1, s3
    addu a1, v0, s3
    daddu t1, s2, zero
    daddu t2, s4, zero
    daddu t3, s1, zero
    jal func_00289B00
    mov.s $f13, $f20
    lw v1, 0x4(s5)
    addu v1, v1, s3
    lw v1, 0x8(v1)
    bnel v1, zero, L00289A4C
    addiu s0, s0, 0x1
    sw zero, 0x8(s5)
    addiu s0, s0, 0x1
L00289A4C:
    lw v1, 0x24(s4)
    slt v1, s0, v1
    bnel v1, zero, L002899FC
    lw v1, 0x4(s5)
L00289A5C:
    beqz s2, L00289A70
    nop
    lw v0, 0xB0(sp)
    jal func_0028D5D0
    sw v0, 0x7C(s2)
L00289A70:
    ld ra, 0xA0(sp)
L00289A74:
    lwc1 $f21, 0x4(sp)
    lq fp, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

