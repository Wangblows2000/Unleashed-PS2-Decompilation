/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F9760(void);
extern "C" void func_0023AF90(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AFBD0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0048E450(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw v1, 0x38(a0)
    daddu s0, a2, zero
    addiu a2, zero, 0x2
    beq v1, a2, L0048E510
    daddu s1, a1, zero
    addiu a1, zero, 0x1
    beql v1, a1, L0048E4F0
    daddu a3, zero, zero
    beql v1, zero, L0048E4A4
    addiu v1, v1, 0x1
    b L0048E62C
    lw a1, 0x10(s2)
L0048E4A4:
    b L0048E7BC
    sw v1, 0x38(s2)
L0048E4AC:
    sll a0, a3, 2
    addu v1, v1, a0
    lw a0, 0x0(v1)
    lw v1, 0x50(a0)
    bnel v1, a2, L0048E4F0
    addiu a3, a3, 0x1
    lw v1, 0x5C(a0)
    lwc1 $f0, 0x0(s0)
    beqz v1, L0048E4EC
    lwc1 $f1, 0x4(s0)
    sw zero, 0x424(v1)
    sw a1, 0x428(v1)
    sw zero, 0x42C(v1)
    swc1 $f0, 0x430(v1)
    swc1 $f1, 0x434(v1)
    sw a1, 0x47C(v1)
L0048E4EC:
    addiu a3, a3, 0x1
L0048E4F0:
    lw v1, 0x10(s2)
    sltu v1, a3, v1
    bnel v1, zero, L0048E4AC
    lw v1, 0xC(s2)
    lw v1, 0x38(s2)
    addiu v1, v1, 0x1
    b L0048E7BC
    sw v1, 0x38(s2)
L0048E510:
    lwc1 $f1, 0x44(s2)
    lwc1 $f0, 0x0(s0)
    c.lt.s $f1, $f0
    bc1tl L0048E7C0
    ld ra, 0x60(sp)
    b L0048E60C
    daddu s5, zero, zero
L0048E52C:
    sll s4, s5, 2
    addiu v1, zero, 0x2
    addu a0, a0, s4
    lw a0, 0x0(a0)
    lw a0, 0x50(a0)
    bnel a0, v1, L0048E60C
    addiu s5, s5, 0x1
    lw a2, 0x40(s2)
    lui v0, 0x85
    lw v1, 0x0(s1)
    sll a1, s5, 5
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sll a2, a2, 2
    addu v1, v1, a2
    lw v1, 0x0(v1)
    addu s3, v1, a1
    sw v0, 0x7C(sp)
    jal func_001F9760
    daddu a1, s3, zero
    lwc1 $f3, 0x74(sp)
    lwc1 $f1, 0x10(s3)
    mtc1 zero, $f0
    nop
    c.le.s $f3, $f0
    swc1 $f1, 0x80(sp)
    lwc1 $f0, 0x14(s3)
    swc1 $f0, 0x84(sp)
    lwc1 $f0, 0x18(s3)
    swc1 $f0, 0x88(sp)
    lw v1, 0xC(s2)
    lwc1 $f4, 0x24(s0)
    lwc1 $f2, 0x20(s0)
    lwc1 $f1, 0x1C(s0)
    addu v1, v1, s4
    lw a1, 0x0(v1)
    lwc1 $f5, 0x4(s0)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0x404(a1)
    swc1 $f1, 0x408(a1)
    swc1 $f3, 0x40C(a1)
    bc1t L0048E5E0
    sw zero, 0x410(a1)
    b L0048E5E8
    swc1 $f2, 0x414(a1)
L0048E5E0:
    neg.s $f2, $f2
    swc1 $f2, 0x414(a1)
L0048E5E8:
    lui v1, 0x85
    swc1 $f4, 0x418(a1)
    addiu a0, zero, 0x2
    sw zero, 0x370(a1)
    addiu v1, v1, -0x5D40
    swc1 $f5, 0x374(a1)
    sw a0, 0x2EC(a1)
    sw v1, 0x7C(sp)
    addiu s5, s5, 0x1
L0048E60C:
    lw v1, 0x10(s2)
    sltu v1, s5, v1
    bnel v1, zero, L0048E52C
    lw a0, 0xC(s2)
    lw v1, 0x38(s2)
    addiu v1, v1, 0x1
    b L0048E7BC
    sw v1, 0x38(s2)
L0048E62C:
    b L0048E65C
    daddu a2, zero, zero
L0048E634:
    sll a0, a2, 2
    addu v1, v1, a0
    lw v1, 0x0(v1)
    lw v1, 0x2EC(v1)
    not v1, v1
    sltu v1, zero, v1
    beql v1, zero, L0048E65C
    addiu a2, a2, 0x1
    b L0048E66C
    addiu v1, zero, 0x1
L0048E65C:
    sltu v1, a2, a1
    bnel v1, zero, L0048E634
    lw v1, 0xC(s2)
    daddu v1, zero, zero
L0048E66C:
    bnez v1, L0048E7BC
    nop
    b L0048E7A4
    daddu s1, zero, zero
L0048E67C:
    sll a1, s1, 2
    addiu v1, zero, 0x2
    addu a0, a0, a1
    lw a1, 0x0(a0)
    lw a0, 0x50(a1)
    bnel a0, v1, L0048E7A4
    addiu s1, s1, 0x1
    lw s0, 0x5C(a1)
    beqz s0, L0048E7A0
    nop
    sw v1, 0x424(s0)
    daddu a0, s0, zero
    lw a1, 0x420(s0)
    jal func_0023AF90
    daddu a2, zero, zero
    lw v1, 0x438(s0)
    bltzl v1, L0048E730
    lw v1, 0x43C(s0)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0048E71C
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0048E70C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7E90
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0048E70C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0048E71C:
    jal func_002AFBD0
    lw a1, 0x438(s0)
    addiu v1, zero, -0x1
    sw v1, 0x438(s0)
    lw v1, 0x43C(s0)
L0048E730:
    bltz v1, L0048E7A0
    nop
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0048E790
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0048E780
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7E90
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0048E780:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0048E790:
    jal func_002AFBD0
    lw a1, 0x43C(s0)
    addiu v1, zero, -0x1
    sw v1, 0x43C(s0)
L0048E7A0:
    addiu s1, s1, 0x1
L0048E7A4:
    lw v1, 0x10(s2)
    sltu v1, s1, v1
    bnel v1, zero, L0048E67C
    lw a0, 0xC(s2)
    addiu v1, zero, -0x1
    sw v1, 0x34(s2)
L0048E7BC:
    ld ra, 0x60(sp)
L0048E7C0:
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

