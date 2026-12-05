/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0034D140(void);
#pragma schedule off
extern "C" asm void func_0034C9A0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, zero, zero
    swc1 $f20, 0x0(sp)
    b L0034CD68
    sb zero, 0x8(a0)
L0034C9D4:
    lw t0, 0x14(s2)
    addu v1, v1, s1
    sll s0, v1, 4
    addu a1, t0, s0
    lw v1, 0x2C(a1)
    blezl v1, L0034CCAC
    lw a0, 0x0(s2)
    lw v1, 0x24(a1)
    addiu a0, a1, 0x20
    mtc1 zero, $f5
    b L0034CA20
    daddu t1, zero, zero
L0034CA04:
    lw a2, 0x8(a0)
    addu a3, a3, t1
    sll a3, a3, 4
    addiu t1, t1, 0x1
    addu a2, a2, a3
    lwc1 $f0, 0x14(a2)
    add.s $f5, $f5, $f0
L0034CA20:
    sltu a2, t1, v1
    bnel a2, zero, L0034CA04
    sll a3, t1, 1
    addiu a2, v1, -0x1
    bltzl a2, L0034CA44
    srl a3, a2, 1
    mtc1 a2, $f0
    b L0034CA5C
    cvt.s.w $f1, $f0
L0034CA44:
    andi a2, a2, 0x1
    or a3, a3, a2
    mtc1 a3, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0034CA5C:
    lwc1 $f0, 0x34(s2)
    addu a3, t0, s0
    lw t0, 0xC(a0)
    daddu t1, zero, zero
    mtc1 zero, $f4
    mul.s $f3, $f0, $f1
    b L0034CA94
    add.s $f5, $f5, $f3
L0034CA7C:
    addu a2, a2, t1
    sll a2, a2, 4
    addiu t1, t1, 0x1
    addu a2, a3, a2
    lwc1 $f0, 0x14(a2)
    add.s $f4, $f4, $f0
L0034CA94:
    sltu a2, t1, t0
    bnel a2, zero, L0034CA7C
    sll a2, t1, 1
    addiu a2, t0, -0x1
    mtc1 a2, $f0
    nop
    cvt.s.w $f2, $f0
    mtc1 zero, $f0
    lwc1 $f1, 0x30(s2)
    adda.s $f0, $f4
    madd.s $f1, $f2, $f1
    c.le.s $f5, $f1
    bc1tl L0034CBFC
    sub.s $f0, $f5, $f3
    beqz s1, L0034CAF0
    sub.s $f2, $f5, $f1
    lui v1, 0x4000
    mtc1 v1, $f0
    nop
    div.s $f0, $f2, $f0
    lwc1 $f1, -0x14(a1)
    add.s $f0, $f1, $f0
    swc1 $f0, -0x14(a1)
L0034CAF0:
    lui v1, 0x4000
    daddu a2, zero, zero
    mtc1 v1, $f0
    nop
    div.s $f1, $f2, $f0
    nop
    nop
    b L0034CB64
    nop
L0034CB14:
    bnel a2, v1, L0034CB44
    lw a1, 0x14(s2)
    lwc1 $f0, 0x30(s2)
    lw a1, 0x14(s2)
    sll v1, a2, 1
    addu v1, v1, a2
    add.s $f0, $f0, $f1
    addu a1, s0, a1
    sll v1, v1, 4
    addu v1, a1, v1
    b L0034CB60
    swc1 $f0, 0x1C(v1)
L0034CB44:
    sll v1, a2, 1
    addu v1, v1, a2
    lwc1 $f0, 0x30(s2)
    sll v1, v1, 4
    addu a1, s0, a1
    addu v1, a1, v1
    swc1 $f0, 0x1C(v1)
L0034CB60:
    addiu a2, a2, 0x1
L0034CB64:
    lw a1, 0xC(a0)
    sltu v1, a2, a1
    bnel v1, zero, L0034CB14
    addiu v1, a1, -0x1
    lui v1, 0x4000
    daddu a2, zero, zero
    neg.s $f1, $f2
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    nop
    b L0034CBDC
    nop
L0034CB9C:
    bnel a2, zero, L0034CBC0
    sll v1, a2, 1
    sll a1, a2, 1
    lw v1, 0x8(a0)
    addu a1, a1, a2
    sll a1, a1, 4
    addu v1, v1, a1
    b L0034CBD8
    swc1 $f1, 0x1C(v1)
L0034CBC0:
    addu a1, v1, a2
    lw v1, 0x8(a0)
    sll a1, a1, 4
    lwc1 $f0, 0x34(s2)
    addu v1, v1, a1
    swc1 $f0, 0x1C(v1)
L0034CBD8:
    addiu a2, a2, 0x1
L0034CBDC:
    lw v1, 0x4(a0)
    sltu v1, a2, v1
    bnez v1, L0034CB9C
    nop
    lw v1, 0xC(a0)
    addiu v1, v1, -0x1
    b L0034CD64
    addu s1, s1, v1
L0034CBFC:
    bltz v1, L0034CC10
    sub.s $f1, $f1, $f0
    mtc1 v1, $f0
    b L0034CC2C
    cvt.s.w $f0, $f0
L0034CC10:
    srl a1, v1, 1
    andi v1, v1, 0x1
    or a1, a1, v1
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0034CC2C:
    nop
    nop
    div.s $f1, $f1, $f0
    lui v1, 0x4000
    daddu a2, zero, zero
    mtc1 v1, $f0
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    b L0034CC98
    nop
L0034CC5C:
    bnel a2, zero, L0034CC80
    sll a1, a2, 1
    sll a1, a2, 1
    lw v1, 0x8(a0)
    addu a1, a1, a2
    sll a1, a1, 4
    addu v1, v1, a1
    b L0034CC94
    swc1 $f0, 0x1C(v1)
L0034CC80:
    lw v1, 0x8(a0)
    addu a1, a1, a2
    sll a1, a1, 4
    addu v1, v1, a1
    swc1 $f1, 0x1C(v1)
L0034CC94:
    addiu a2, a2, 0x1
L0034CC98:
    lw v1, 0x4(a0)
    sltu v1, a2, v1
    bnez v1, L0034CC5C
    nop
    lw a0, 0x0(s2)
L0034CCAC:
    addiu v1, zero, 0x3
    bnel a0, v1, L0034CD58
    lwc1 $f0, 0x30(s2)
    lw s3, 0x10(s2)
    mtc1 zero, $f20
    b L0034CCF8
    daddu s4, zero, zero
L0034CCC8:
    lw v0, 0x14(s2)
    addu v1, v1, s4
    sll v1, v1, 4
    addu s5, v0, v1
    jal func_0034D140
    daddu a0, s5, zero
    lwc1 $f2, 0x14(s5)
    addiu s4, s4, 0x1
    mtc1 zero, $f1
    nop
    adda.s $f1, $f20
    madd.s $f20, $f2, $f0
L0034CCF8:
    lw v1, 0x10(s2)
    sltu v1, s4, v1
    bnel v1, zero, L0034CCC8
    sll v1, s4, 1
    lwc1 $f0, 0x20(s2)
    addiu v1, s3, -0x1
    bltz v1, L0034CD24
    sub.s $f1, $f0, $f20
    mtc1 v1, $f0
    b L0034CD40
    cvt.s.w $f0, $f0
L0034CD24:
    srl a0, v1, 1
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0034CD40:
    nop
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    nop
L0034CD58:
    lw v1, 0x14(s2)
    addu v1, v1, s0
    swc1 $f0, 0x1C(v1)
L0034CD64:
    addiu s1, s1, 0x1
L0034CD68:
    lw v1, 0x10(s2)
    sltu v1, s1, v1
    bnel v1, zero, L0034C9D4
    sll v1, s1, 1
    ld ra, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

