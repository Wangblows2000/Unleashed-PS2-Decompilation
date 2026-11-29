/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00343750(void) {
    addiu sp, sp, -0xF0
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0xB0(sp)
    sw a1, 0xC0(sp)
    sw a2, 0xD0(sp)
    sw a3, 0xE0(sp)
    lw v1, 0xC0(sp)
    beqz v1, L003439F4
    nop
    lw v1, 0xB0(sp)
    addiu s5, v1, 0x54
    lw v1, 0xC0(sp)
    addiu v1, v1, -0xA
    sll a0, v1, 3
    lw v1, 0x0(s5)
    addu v1, v1, a0
    sw v1, 0xA8(sp)
    lw s7, 0xA8(sp)
    lw v1, 0x0(s7)
    sw v1, 0xA4(sp)
    lw v1, 0xA4(sp)
    sw v1, 0xA0(sp)
    lw s0, 0xA0(sp)
    lw v1, 0x0(s0)
    sw v1, 0xAC(sp)
    lw v1, 0xB0(sp)
    addiu s4, v1, 0x48
    lw v1, 0xAC(sp)
    sll a0, v1, 3
    lw v1, 0x0(s4)
    addu v1, v1, a0
    sw v1, 0x9C(sp)
    lw v1, 0x9C(sp)
    sw v1, 0x98(sp)
    lw s6, 0x98(sp)
    lw v1, 0x0(s6)
    sw v1, 0x94(sp)
    lw fp, 0x94(sp)
    daddu s1, fp, zero
    lw v1, 0xD0(sp)
    beqz v1, L003438B8
    nop
    lwc1 $f1, 0xC(s0)
    lwc1 $f0, 0x4(s0)
    sub.s $f1, $f1, $f0
    lw v1, 0x38(s1)
    bltz v1, L00343844
    nop
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    b L00343860
    nop
L00343844:
    srl a0, v1, 1
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00343860:
    mul.s $f2, $f0, $f1
    lw v1, 0x38(s1)
    bltz v1, L00343884
    nop
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    b L003438A0
    nop
L00343884:
    srl a0, v1, 1
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L003438A0:
    lwc1 $f0, -0x7EF8(gp)
    nop
    div.s $f0, $f0, $f1
    sub.s $f0, $f2, $f0
    lw v1, 0xD0(sp)
    swc1 $f0, 0x0(v1)
L003438B8:
    lw v1, 0xE0(sp)
    beqz v1, L00343964
    nop
    lwc1 $f1, 0x10(s0)
    lwc1 $f0, 0x8(s0)
    sub.s $f1, $f1, $f0
    lw v1, 0x3C(s1)
    bltz v1, L003438F0
    nop
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    b L0034390C
    nop
L003438F0:
    srl a0, v1, 1
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0034390C:
    mul.s $f2, $f0, $f1
    lw v1, 0x3C(s1)
    bltz v1, L00343930
    nop
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    b L0034394C
    nop
L00343930:
    srl a0, v1, 1
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0034394C:
    lwc1 $f0, -0x7EF8(gp)
    nop
    div.s $f0, $f0, $f1
    sub.s $f0, $f2, $f0
    lw v1, 0xE0(sp)
    swc1 $f0, 0x0(v1)
L00343964:
    lw v1, 0xD0(sp)
    lwc1 $f0, 0x0(v1)
    cvt.w.s $f0, $f0
    mfc1 s3, $f0
    lw v1, 0xE0(sp)
    lwc1 $f0, 0x0(v1)
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
    mtc1 s3, $f0
    nop
    cvt.s.w $f1, $f0
    lw v1, 0xB0(sp)
    lwc1 $f0, 0xC8(v1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s3, $f0
    mtc1 s2, $f0
    nop
    cvt.s.w $f1, $f0
    lw v1, 0xB0(sp)
    lwc1 $f0, 0xCC(v1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
    mtc1 s3, $f0
    nop
    cvt.s.w $f0, $f0
    lw v1, 0xD0(sp)
    swc1 $f0, 0x0(v1)
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    lw v1, 0xE0(sp)
    swc1 $f0, 0x0(v1)
    b L00343A24
    nop
L003439F4:
    lw v1, 0xD0(sp)
    beqz v1, L00343A0C
    nop
    mtc1 zero, $f0
    lw v1, 0xD0(sp)
    swc1 $f0, 0x0(v1)
L00343A0C:
    lw v1, 0xE0(sp)
    beqz v1, L00343A24
    nop
    mtc1 zero, $f0
    lw v1, 0xE0(sp)
    swc1 $f0, 0x0(v1)
L00343A24:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0xF0
    jr ra
    nop
}
#pragma schedule on

