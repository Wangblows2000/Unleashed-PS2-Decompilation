/* ASM FALLBACK: 4 C attempts did not reproduce the original (float scheduling in second branch, beq vs beql) */
#include "common.h"
extern "C" void func_00516E00(void);
#pragma schedule off
extern "C" asm void func_00528C40(void) {
    addiu sp, sp, -0xA0
    addiu v1, zero, 0x1
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, -0x42A0(gp)
    beq a0, v1, L00528EF0
    nop
    lui v0, 0x3F80
    lui v1, 0x8A
    mtc1 v0, $f3
    lui v0, 0x8A
    lwc1 $f2, -0x3920(v1)
    lwc1 $f1, -0x390C(v0)
    div.s $f21, $f3, $f2
    lui v1, 0x8A
    lui v0, 0x8A
    div.s $f20, $f3, $f1
    lwc1 $f0, -0x38B4(v1)
    lwc1 $f1, -0x385C(v0)
    neg.s $f2, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    div.s $f0, $f1, $f2
    nop
    mul.s $f22, $f20, $f0
    jal func_00516E00
    madd.s $f12, $f22, $f22
    nop
    nop
    div.s $f1, $f22, $f0
    lui a2, 0x3F80
    lui a0, 0x8A
    lui v1, 0x8A
    lui v0, 0x8A
    lui a1, 0x8A
    mtc1 a2, $f3
    nop
    div.s $f0, $f3, $f0
    swc1 $f1, -0x3F5C(a0)
    lwc1 $f2, -0x3860(v1)
    lwc1 $f1, -0x38B4(v0)
    swc1 $f0, -0x3F60(a1)
    div.s $f0, $f2, $f1
    mul.s $f22, $f20, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    jal func_00516E00
    madd.s $f12, $f22, $f22
    nop
    nop
    div.s $f1, $f22, $f0
    lui a2, 0x3F80
    lui a0, 0x8A
    lui v1, 0x8A
    lui v0, 0x8A
    lui a1, 0x8A
    mtc1 a2, $f4
    swc1 $f1, -0x3F54(a0)
    div.s $f3, $f4, $f0
    lwc1 $f2, -0x3868(v1)
    lwc1 $f1, -0x38B8(v0)
    div.s $f0, $f2, $f1
    mul.s $f22, $f21, $f0
    mtc1 zero, $f0
    neg.s $f1, $f3
    adda.s $f0, $f4
    swc1 $f1, -0x3F58(a1)
    jal func_00516E00
    madd.s $f12, $f22, $f22
    nop
    nop
    div.s $f1, $f22, $f0
    lui a2, 0x3F80
    lui a0, 0x8A
    lui v1, 0x8A
    lui v0, 0x8A
    lui a1, 0x8A
    mtc1 a2, $f3
    nop
    div.s $f0, $f3, $f0
    swc1 $f1, -0x3F4C(a0)
    lwc1 $f2, -0x38B8(v1)
    swc1 $f0, -0x3F50(a1)
    lwc1 $f1, -0x3864(v0)
    neg.s $f0, $f2
    div.s $f0, $f1, $f0
    mul.s $f22, $f21, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    jal func_00516E00
    madd.s $f12, $f22, $f22
    nop
    nop
    div.s $f1, $f22, $f0
    lui a2, 0x3F80
    lui v1, 0x8A
    lui a1, 0x44FF
    lui v0, 0x8A
    lui a0, 0x8A
    mtc1 a2, $f4
    swc1 $f1, -0x3F44(v1)
    div.s $f3, $f4, $f0
    lwc1 $f1, -0x38B4(v0)
    mtc1 a1, $f2
    nop
    div.s $f0, $f2, $f1
    mul.s $f20, $f20, $f0
    neg.s $f0, $f3
    swc1 $f0, -0x3F48(a0)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f4
    jal func_00516E00
    madd.s $f12, $f20, $f20
    nop
    nop
    div.s $f1, $f20, $f0
    lui t0, 0x3F80
    lui a1, 0x8A
    lui v1, 0x8A
    lui a3, 0x44FF
    lui v0, 0x8A
    lui a0, 0x8A
    lui a2, 0x8A
    mtc1 t0, $f4
    nop
    div.s $f3, $f4, $f0
    swc1 $f1, -0x3F3C(a1)
    swc1 $f1, -0x3F34(v1)
    lwc1 $f1, -0x38B8(v0)
    mtc1 a3, $f2
    nop
    swc1 $f3, -0x3F40(a2)
    div.s $f0, $f2, $f1
    mul.s $f20, $f21, $f0
    neg.s $f0, $f3
    swc1 $f0, -0x3F38(a0)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f4
    jal func_00516E00
    madd.s $f12, $f20, $f20
    nop
    nop
    div.s $f1, $f20, $f0
    lui a1, 0x8A
    lui v1, 0x8A
    lui a3, 0x3F80
    lui a2, 0x8A
    lui a0, 0x8A
    swc1 $f1, -0x3F2C(a1)
    swc1 $f1, -0x3F24(v1)
    mtc1 a3, $f1
    nop
    div.s $f0, $f1, $f0
    swc1 $f0, -0x3F30(a2)
    neg.s $f0, $f0
    b L00529038
    swc1 $f0, -0x3F28(a0)
L00528EF0:
    lui v1, 0x8A
    lui a0, 0x4000
    lwc1 $f1, -0x390C(v1)
    lui s7, 0x44FF
    mtc1 a0, $f4
    lui t5, 0x8A
    lui a0, 0x8A
    lui t4, 0x8A
    lui v1, 0x8A
    lui s5, 0x8A
    lwc1 $f0, -0x38EC(v1)
    lui s2, 0x8A
    lwc1 $f8, -0x38B4(a0)
    lui s0, 0x8A
    lui t8, 0x8A
    lui s4, 0x8A
    div.s $f0, $f0, $f1
    lui v1, 0x8A
    lui t7, 0x8A
    lui t6, 0x8A
    lui s6, 0x8A
    lui t2, 0x8A
    lui a3, 0x8A
    lui a1, 0x8A
    lui s1, 0x8A
    lui t1, 0x8A
    lui t9, 0x8A
    lui t3, 0x8A
    lui a2, 0x8A
    lui s3, 0x8A
    lui t0, 0x8A
    lui a0, 0x8A
    div.s $f1, $f4, $f1
    neg.s $f0, $f0
    div.s $f9, $f1, $f4
    swc1 $f0, -0x3F5C(s5)
    swc1 $f0, -0x3F54(s2)
    swc1 $f0, -0x3F3C(s0)
    swc1 $f0, -0x3F34(t8)
    lwc1 $f0, -0x3860(s4)
    lwc1 $f1, -0x3920(t7)
    lwc1 $f7, -0x385C(v1)
    div.s $f6, $f0, $f8
    lui v1, 0x8A
    lwc1 $f0, -0x38F0(t6)
    mtc1 s7, $f5
    lwc1 $f3, -0x38B8(t5)
    div.s $f0, $f0, $f1
    div.s $f1, $f4, $f1
    div.s $f4, $f1, $f4
    neg.s $f1, $f8
    div.s $f1, $f7, $f1
    mul.s $f1, $f9, $f1
    neg.s $f0, $f0
    swc1 $f1, -0x3F60(s6)
    div.s $f1, $f5, $f8
    mul.s $f1, $f9, $f1
    swc1 $f1, -0x3F40(s1)
    neg.s $f1, $f1
    swc1 $f0, -0x3F4C(t2)
    swc1 $f0, -0x3F44(a3)
    swc1 $f0, -0x3F2C(a1)
    swc1 $f0, -0x3F24(v1)
    lwc1 $f0, -0x3868(t1)
    swc1 $f1, -0x3F38(t9)
    neg.s $f7, $f9
    div.s $f1, $f0, $f3
    div.s $f0, $f5, $f3
    mul.s $f0, $f4, $f0
    mul.s $f6, $f7, $f6
    swc1 $f0, -0x3F30(a2)
    neg.s $f0, $f0
    lwc1 $f2, -0x3864(t4)
    neg.s $f3, $f3
    swc1 $f6, -0x3F58(s3)
    div.s $f2, $f2, $f3
    mul.s $f2, $f4, $f2
    swc1 $f2, -0x3F50(t3)
    neg.s $f2, $f4
    mul.s $f1, $f2, $f1
    swc1 $f1, -0x3F48(t0)
    swc1 $f0, -0x3F28(a0)
L00529038:
    ld ra, 0x90(sp)
    lwc1 $f22, 0x8(sp)
    lq s7, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

