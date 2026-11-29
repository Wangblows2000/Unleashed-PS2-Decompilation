/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002C5C30(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_0047E560(void) {
    addiu sp, sp, -0x20
    mtc1 zero, $f0
    sd ra, 0x10(sp)
    c.eq.s $f12, $f0
    bc1t L0047E708
    sq s0, 0x0(sp)
    cvt.w.s $f0, $f12
    lw v1, -0x4770(gp)
    daddu a0, zero, zero
    addiu s0, v1, 0x20
    mfc1 v1, $f0
    swc1 $f15, -0x4768(gp)
    sw v1, -0x4760(gp)
    b L0047E6FC
    swc1 $f16, -0x4764(gp)
    lbu v1, 0x154(s0)
L0047E5A0:
    bnel v1, zero, L0047E6F8
    addiu a0, a0, 0x1
    addiu v0, zero, 0x1
    lui a1, 0x8A
    sb v0, 0x154(s0)
    daddu a3, zero, zero
    swc1 $f13, 0x140(s0)
    addiu a1, a1, -0x8000
    swc1 $f14, 0x144(s0)
L0047E5C4:
    lwc1 $f0, 0x140(s0)
    sll v1, a3, 3
    sll v0, a3, 2
    addu a2, s0, v1
    addu a0, a1, v0
    addu v1, s0, v0
    swc1 $f0, 0x0(a2)
    addiu a3, a3, 0x1
    lwc1 $f0, 0x144(s0)
    slti v0, a3, 0x14
    swc1 $f0, 0x4(a2)
    lwc1 $f0, 0x0(a0)
    bnez v0, L0047E5C4
    swc1 $f0, 0xF0(v1)
    lui v0, 0x4248
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f13
    add.s $f1, $f1, $f14
    swc1 $f13, 0xA0(s0)
    swc1 $f14, 0xA4(s0)
    swc1 $f13, 0xB4(s0)
    swc1 $f1, 0xB8(s0)
    swc1 $f0, 0xC8(s0)
    swc1 $f14, 0xCC(s0)
    swc1 $f0, 0xDC(s0)
    jal func_00680488
    swc1 $f1, 0xE0(s0)
    mtc1 v0, $f0
    lui a0, 0x3000
    cvt.s.w $f1, $f0
    lui v1, 0x41C8
    lui v0, 0x4120
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    sub.s $f0, $f1, $f0
    jal func_00680488
    swc1 $f0, 0x148(s0)
    mtc1 v0, $f0
    lui a2, 0x3000
    cvt.s.w $f1, $f0
    lui a1, 0x40A0
    lui a0, 0x4220
    addiu v1, zero, 0x1
    mtc1 a2, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 a1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 a0, $f0
    nop
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x14C(s0)
    sw zero, 0x150(s0)
    sb v1, 0x155(s0)
    lbu v1, -0x475C(gp)
    beql v1, zero, L0047E70C
    ld ra, 0x10(sp)
    lw v1, -0x4760(gp)
    beqz v1, L0047E708
    nop
    lui v0, 0x25
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L0047E708
    nop
    addiu a0, a0, 0x1
L0047E6F8:
    addiu s0, s0, 0x158
L0047E6FC:
    slti v1, a0, 0x20
    bnel v1, zero, L0047E5A0
    lbu v1, 0x154(s0)
L0047E708:
    ld ra, 0x10(sp)
L0047E70C:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

