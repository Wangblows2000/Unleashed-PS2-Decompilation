/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_00289640(void);
extern "C" void func_0028DEF0(void);
extern "C" void func_0028DF20(void);
extern "C" void func_0028F580(void);
extern "C" void func_0028F630(void);
extern "C" void func_0067B5B0(void);
extern "C" void func_00681AF0(void);
#pragma schedule off
extern "C" asm void func_0028E420(void) {
    addiu sp, sp, -0xF0
    sd ra, 0xB0(sp)
    sq fp, 0xA0(sp)
    sq s7, 0x90(sp)
    daddu fp, a2, zero
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    daddu s5, a0, zero
    sq s3, 0x50(sp)
    daddu s4, a1, zero
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f27, 0x1C(sp)
    daddu s0, a3, zero
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    beqz s0, L0028E9C4
    swc1 $f20, 0x0(sp)
    lw v1, 0x4(s0)
    beql v1, zero, L0028E9C8
    ld ra, 0xB0(sp)
    lw v0, 0x94(s5)
    beql v0, zero, L0028E4CC
    lw v0, 0x64(s5)
    lw v0, 0x13C(s5)
    beql v0, zero, L0028E4C0
    sw zero, 0x8C(s5)
    lw a0, 0x8C(s5)
    beqz a0, L0028E4C8
    nop
    jal func_0028DF20
    nop
    b L0028E4C8
    sw zero, 0x8C(s5)
L0028E4C0:
    sw zero, 0x90(s5)
    sw zero, 0x94(s5)
L0028E4C8:
    lw v0, 0x64(s5)
L0028E4CC:
    lw a2, 0x48(s4)
    beqz v0, L0028E4DC
    lw s3, 0x44(s4)
    daddu s3, v0, zero
L0028E4DC:
    lw v0, 0x68(s5)
    beql v0, zero, L0028E4F0
    lw a0, 0x8(s0)
    daddu a2, v0, zero
    lw a0, 0x8(s0)
L0028E4F0:
    jal func_00289640
    lw a1, 0x0(s0)
    lw v1, 0x4(s0)
    sll v0, v0, 3
    daddu a0, s3, zero
    addu v0, v1, v0
    jal func_00681AF0
    sq v0, 0xD0(sp)
    daddu s6, v0, zero
    blez s6, L0028E9C4
    nop
    lw v0, 0x0(s4)
    mtc1 zero, $f27
    blezl v0, L0028E558
    lwc1 $f1, 0x18(s4)
    lui v0, 0xFFF0
    ori v0, v0, 0xBDC0
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    lwc1 $f27, 0x70(s5)
    c.le.s $f27, $f0
    bc1f L0028E554
    nop
    lwc1 $f27, 0x4C(s4)
L0028E554:
    lwc1 $f1, 0x18(s4)
L0028E558:
    lui v0, 0x4180
    lwc1 $f0, 0x10(s4)
    addiu a0, sp, 0xEC
    addiu a1, sp, 0xE8
    mtc1 zero, $f26
    sub.s $f25, $f1, $f0
    sw v0, 0xEC(sp)
    jal func_0028F630
    sw v0, 0xE8(sp)
    sll v1, s6, 2
    lui a1, 0x7D
    addu v0, v1, s6
    addiu a1, a1, -0x4770
    sll s0, v0, 5
    addiu a2, zero, 0x1BD
    jal func_0028DEF0
    addu a0, v1, s0
    sll a1, s6, 2
    sw v0, 0x8C(s5)
    addu a1, a1, s6
    addu a0, v0, s0
    sll a1, a1, 4
    addiu v1, zero, 0x1
    addu a1, v0, a1
    daddu s2, zero, zero
    sw a1, 0x90(s5)
    daddu s1, zero, zero
    sw a0, 0x94(s5)
    sw v1, 0x13C(s5)
    lw s0, 0x8C(s5)
    lwc1 $f20, 0xC(s4)
    lwc1 $f21, 0x10(s4)
    lwc1 $f22, 0x18(s4)
    lwc1 $f23, 0x20(s4)
    lwc1 $f24, 0x28(s4)
    b L0028E878
    daddu s7, zero, zero
L0028E5EC:
    xori v0, a0, 0x20
    andi v1, v0, 0xFF
    slti v0, v1, 0xA1
    bnel v0, zero, L0028E618
    daddu v0, zero, zero
    slti at, v1, 0xD6
    beqz at, L0028E614
    nop
    b L0028E618
    addiu v0, zero, 0x1
L0028E614:
    daddu v0, zero, zero
L0028E618:
    beql v0, zero, L0028E638
    andi v0, a0, 0xFF
    lbu v0, 0x1(s3)
    andi v1, a0, 0xFF
    sll v1, v1, 8
    addiu s7, s7, 0x1
    or v0, v1, v0
    addiu s3, s3, 0x1
L0028E638:
    sw v0, 0xE0(sp)
    lui t0, 0x29
    addiu v0, zero, -0x1
    addiu a0, sp, 0xE0
    sw v0, 0xE4(sp)
    addiu a3, zero, 0x8
    lq v0, 0xD0(sp)
    addiu t0, t0, -0x20C0
    lw a2, 0x0(v0)
    lw a1, 0x4(v0)
    jal func_0067B5B0
    addiu s3, s3, 0x1
    beql v0, zero, L0028E674
    addiu a1, zero, -0x1
    lw a1, 0x4(v0)
L0028E674:
    bgezl a1, L0028E744
    sll a0, a1, 2
    lw a0, 0x94(s5)
    sll a1, s2, 2
    sll v1, s1, 2
    addiu a2, zero, -0x1
    addu v1, v1, s1
    addiu s2, s2, 0x1
    addu a0, a0, a1
    sll v1, v1, 2
    sw a2, 0x0(a0)
    add.s $f3, $f20, $f26
    addu a0, s0, v1
    addiu s1, s1, 0x4
    lwc1 $f0, 0xE8(sp)
    div.s $f4, $f0, $f25
    mul.s $f0, $f21, $f4
    swc1 $f3, 0x0(a0)
    swc1 $f0, 0x4(a0)
    lw v1, 0x48(s5)
    mul.s $f2, $f22, $f4
    sw v1, 0x8(a0)
    sw zero, 0xC(a0)
    sw zero, 0x10(a0)
    mul.s $f1, $f23, $f4
    swc1 $f3, 0x14(a0)
    swc1 $f2, 0x18(a0)
    lw v1, 0x4C(s5)
    mul.s $f0, $f24, $f4
    sw v1, 0x1C(a0)
    sw zero, 0x20(a0)
    sw zero, 0x24(a0)
    lwc1 $f2, 0xEC(sp)
    add.s $f2, $f2, $f3
    swc1 $f2, 0x28(a0)
    swc1 $f1, 0x2C(a0)
    lw v1, 0x50(s5)
    sw v1, 0x30(a0)
    sw zero, 0x34(a0)
    sw zero, 0x38(a0)
    lwc1 $f1, 0xEC(sp)
    add.s $f1, $f1, $f3
    swc1 $f1, 0x3C(a0)
    swc1 $f0, 0x40(a0)
    lw v1, 0x54(s5)
    sw v1, 0x44(a0)
    sw zero, 0x48(a0)
    sw zero, 0x4C(a0)
    lwc1 $f0, 0xEC(sp)
    add.s $f0, $f0, $f27
    b L0028E874
    add.s $f26, $f26, $f0
L0028E744:
    lw v1, 0x20(fp)
    addu a0, a0, a1
    sll a3, s2, 2
    sll a0, a0, 2
    lw a1, 0x94(s5)
    addu v1, v1, a0
    sll a0, s1, 2
    lw t0, 0x0(v1)
    addu a0, a0, s1
    addu a1, a1, a3
    sll a0, a0, 2
    addiu s1, s1, 0x4
    addu a2, s0, a0
    sw t0, 0x0(a1)
    addu a0, a3, s2
    lw a1, 0x18(fp)
    lw a3, 0x0(v1)
    sll a0, a0, 4
    lwc1 $f1, 0xC(v1)
    addu a0, s0, a0
    lwc1 $f0, 0x4(v1)
    addiu s2, s2, 0x1
    sll a3, a3, 3
    addu a1, a1, a3
    sub.s $f0, $f1, $f0
    lwc1 $f2, 0x0(a1)
    lwc1 $f1, 0x10(v1)
    lwc1 $f3, 0x4(a1)
    mul.s $f2, $f2, $f0
    lwc1 $f0, 0x8(v1)
    add.s $f5, $f20, $f26
    sub.s $f0, $f1, $f0
    mul.s $f0, $f3, $f0
    div.s $f4, $f0, $f25
    mul.s $f0, $f21, $f4
    swc1 $f5, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw a1, 0x48(s5)
    mul.s $f3, $f22, $f4
    sw a1, 0x8(a2)
    lwc1 $f0, 0x4(v1)
    mul.s $f1, $f23, $f4
    swc1 $f0, 0xC(a2)
    mul.s $f0, $f24, $f4
    lwc1 $f4, 0x8(v1)
    add.s $f2, $f2, $f5
    swc1 $f4, 0x10(a2)
    swc1 $f5, 0x14(a2)
    swc1 $f3, 0x18(a2)
    lw a1, 0x4C(s5)
    sw a1, 0x1C(a2)
    lwc1 $f3, 0x4(v1)
    swc1 $f3, 0x20(a2)
    lwc1 $f3, 0x10(v1)
    swc1 $f3, 0x24(a2)
    swc1 $f2, 0x28(a2)
    swc1 $f1, 0x2C(a2)
    lw a1, 0x50(s5)
    sw a1, 0x30(a2)
    lwc1 $f1, 0xC(v1)
    swc1 $f1, 0x34(a2)
    lwc1 $f1, 0x8(v1)
    swc1 $f1, 0x38(a2)
    swc1 $f2, 0x3C(a2)
    swc1 $f0, 0x40(a2)
    lw a1, 0x54(s5)
    sw a1, 0x44(a2)
    lwc1 $f0, 0xC(v1)
    swc1 $f0, 0x48(a2)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x4C(a2)
    lwc1 $f1, 0x28(a0)
    lwc1 $f0, 0x0(a0)
    sub.s $f0, $f1, $f0
    add.s $f0, $f27, $f0
    add.s $f26, $f26, $f0
L0028E874:
    addiu s7, s7, 0x1
L0028E878:
    slt v1, s7, s6
    bnel v1, zero, L0028E5EC
    lbu a0, 0x0(s3)
    sll v1, s2, 2
    sw s2, 0x88(s5)
    addu v1, v1, s2
    daddu s1, zero, zero
    sll v1, v1, 4
    daddu fp, zero, zero
    addu v1, v1, s0
    lwc1 $f2, -0x28(v1)
    lwc1 $f3, 0x0(s0)
    lwc1 $f1, 0xC(s4)
    lwc1 $f0, 0x1C(s4)
    sub.s $f21, $f2, $f3
    sub.s $f0, $f0, $f1
    div.s $f0, $f21, $f0
    nop
    mul.s $f0, $f1, $f0
    b L0028E96C
    sub.s $f20, $f0, $f3
L0028E8CC:
    daddu s4, zero, zero
    addu v0, v0, s1
    sll s3, v0, 2
    addu v0, s0, s3
    sq v0, 0xC0(sp)
L0028E8E0:
    sll v0, s4, 2
    addu v1, s1, s4
    addu a0, v0, s4
    sll v0, v1, 2
    sll s6, a0, 2
    addu v0, v0, v1
    sll v1, v0, 2
    lq v0, 0xC0(sp)
    addu a0, s0, v1
    addiu a1, a0, 0x4
    addu s7, v0, s6
    lwc1 $f0, 0x0(s7)
    add.s $f0, $f0, $f20
    jal func_0028F580
    swc1 $f0, 0x0(s7)
    lw a0, 0x90(s5)
    addiu s4, s4, 0x1
    lwc1 $f0, 0xC(s7)
    addiu a1, zero, -0x1
    slti v1, s4, 0x4
    addu a0, s3, a0
    addu a0, a0, s6
    swc1 $f0, 0xC(a0)
    lw a0, 0x90(s5)
    lwc1 $f0, 0x10(s7)
    addu a0, s3, a0
    addu a0, a0, s6
    swc1 $f0, 0x10(a0)
    lw a0, 0x90(s5)
    addu a0, s3, a0
    addu a0, a0, s6
    bnez v1, L0028E8E0
    sw a1, 0x8(a0)
    addiu s1, s1, 0x4
    addiu fp, fp, 0x1
L0028E96C:
    slt v1, fp, s2
    bnel v1, zero, L0028E8CC
    sll v0, s1, 2
    swc1 $f21, 0x6C(s5)
    lui v1, 0xFFDF
    sw zero, 0x140(s5)
    ori a3, v1, 0xFFFF
    lw t0, 0x7C(s5)
    lui v1, 0xFFF7
    ori a1, v1, 0xFFFF
    addiu a2, zero, -0x81
    addiu a0, zero, -0xF01
    addiu v1, zero, -0x1
    and a3, t0, a3
    and a2, a3, a2
    sw a3, 0x7C(s5)
    and a1, a2, a1
    sw a2, 0x7C(s5)
    and a0, a1, a0
    sw a1, 0x7C(s5)
    sw a0, 0x7C(s5)
    sw v1, 0x44(s5)
L0028E9C4:
    ld ra, 0xB0(sp)
L0028E9C8:
    lwc1 $f27, 0x1C(sp)
    lq fp, 0xA0(sp)
    lwc1 $f26, 0x18(sp)
    lq s7, 0x90(sp)
    lwc1 $f25, 0x14(sp)
    lq s6, 0x80(sp)
    lwc1 $f24, 0x10(sp)
    lq s5, 0x70(sp)
    lwc1 $f23, 0xC(sp)
    lq s4, 0x60(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

