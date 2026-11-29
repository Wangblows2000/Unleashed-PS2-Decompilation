/* ASM FALLBACK: C attempts did not reproduce the original FPU scheduling of the cofactor rows */
#include "common.h"
#pragma schedule off
extern "C" asm void func_000D7B90(void) {
    lwc1 $f10, 0x14(a1)
    lwc1 $f1, 0x0(a1)
    lwc1 $f8, 0x24(a1)
    lwc1 $f9, 0x28(a1)
    mul.s $f0, $f1, $f10
    lwc1 $f7, 0x10(a1)
    mula.s $f9, $f0
    lwc1 $f6, 0x8(a1)
    mul.s $f0, $f7, $f8
    lwc1 $f3, 0x4(a1)
    madda.s $f6, $f0
    lwc1 $f5, 0x20(a1)
    mul.s $f0, $f7, $f3
    mul.s $f2, $f1, $f8
    mul.s $f3, $f5, $f3
    lwc1 $f4, 0x18(a1)
    mtc1 zero, $f1
    madda.s $f4, $f3
    msuba.s $f4, $f2
    msuba.s $f9, $f0
    mul.s $f0, $f5, $f10
    msub.s $f3, $f6, $f0
    c.eq.s $f1, $f3
    bc1t L000D7E9C
    nop
    mul.s $f0, $f10, $f9
    lui a2, 0x3F80
    addiu v1, zero, 0x1
    adda.s $f1, $f0
    mtc1 a2, $f0
    nop
    div.s $f0, $f0, $f3
    msub.s $f2, $f4, $f8
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x0(a0)
    lwc1 $f3, 0x8(a1)
    lwc1 $f2, 0x24(a1)
    lwc1 $f5, 0x4(a1)
    lwc1 $f4, 0x28(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x4(a0)
    lwc1 $f3, 0x4(a1)
    lwc1 $f2, 0x18(a1)
    lwc1 $f5, 0x8(a1)
    lwc1 $f4, 0x14(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x8(a0)
    sw zero, 0xC(a0)
    lwc1 $f3, 0x18(a1)
    lwc1 $f2, 0x20(a1)
    lwc1 $f5, 0x10(a1)
    lwc1 $f4, 0x28(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x10(a0)
    lwc1 $f3, 0x0(a1)
    lwc1 $f2, 0x28(a1)
    lwc1 $f5, 0x8(a1)
    lwc1 $f4, 0x20(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x14(a0)
    lwc1 $f3, 0x8(a1)
    lwc1 $f2, 0x10(a1)
    lwc1 $f5, 0x0(a1)
    lwc1 $f4, 0x18(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x18(a0)
    sw zero, 0x1C(a0)
    lwc1 $f3, 0x10(a1)
    lwc1 $f2, 0x24(a1)
    lwc1 $f5, 0x14(a1)
    lwc1 $f4, 0x20(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x20(a0)
    lwc1 $f3, 0x4(a1)
    lwc1 $f2, 0x20(a1)
    lwc1 $f5, 0x0(a1)
    lwc1 $f4, 0x24(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x24(a0)
    lwc1 $f3, 0x0(a1)
    lwc1 $f2, 0x14(a1)
    lwc1 $f5, 0x4(a1)
    lwc1 $f4, 0x10(a1)
    mul.s $f2, $f3, $f2
    adda.s $f1, $f2
    msub.s $f2, $f5, $f4
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x28(a0)
    sw zero, 0x2C(a0)
    lwc1 $f11, 0x14(a1)
    lwc1 $f3, 0x28(a1)
    lwc1 $f5, 0x10(a1)
    lwc1 $f4, 0x24(a1)
    mul.s $f6, $f11, $f3
    mul.s $f3, $f5, $f3
    mul.s $f5, $f5, $f4
    lwc1 $f2, 0x18(a1)
    lwc1 $f12, 0x20(a1)
    lwc1 $f10, 0x38(a1)
    mul.s $f4, $f2, $f4
    mul.s $f7, $f2, $f12
    mul.s $f2, $f11, $f12
    mul.s $f2, $f10, $f2
    lwc1 $f9, 0x34(a1)
    adda.s $f1, $f2
    lwc1 $f8, 0x30(a1)
    madd.s $f2, $f9, $f3
    adda.s $f1, $f2
    madd.s $f2, $f8, $f4
    adda.s $f1, $f2
    msub.s $f2, $f10, $f5
    adda.s $f1, $f2
    msub.s $f2, $f8, $f6
    adda.s $f1, $f2
    msub.s $f2, $f9, $f7
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x30(a0)
    lwc1 $f10, 0x24(a1)
    lwc1 $f2, 0x8(a1)
    lwc1 $f3, 0x20(a1)
    lwc1 $f12, 0x4(a1)
    mul.s $f7, $f2, $f10
    mul.s $f4, $f2, $f3
    lwc1 $f13, 0x28(a1)
    mul.s $f6, $f12, $f3
    lwc1 $f5, 0x0(a1)
    mul.s $f2, $f12, $f13
    lwc1 $f11, 0x30(a1)
    mul.s $f3, $f5, $f10
    mul.s $f2, $f11, $f2
    lwc1 $f9, 0x38(a1)
    adda.s $f1, $f2
    lwc1 $f8, 0x34(a1)
    madd.s $f2, $f9, $f3
    adda.s $f1, $f2
    madd.s $f2, $f8, $f4
    mul.s $f5, $f5, $f13
    adda.s $f1, $f2
    msub.s $f2, $f8, $f5
    adda.s $f1, $f2
    msub.s $f2, $f9, $f6
    adda.s $f1, $f2
    msub.s $f2, $f11, $f7
    mul.s $f2, $f0, $f2
    swc1 $f2, 0x34(a0)
    lwc1 $f11, 0x4(a1)
    lwc1 $f3, 0x18(a1)
    lwc1 $f5, 0x0(a1)
    lwc1 $f4, 0x14(a1)
    mul.s $f6, $f11, $f3
    mul.s $f3, $f5, $f3
    mul.s $f5, $f5, $f4
    lwc1 $f2, 0x8(a1)
    lwc1 $f12, 0x10(a1)
    lwc1 $f10, 0x38(a1)
    mul.s $f4, $f2, $f4
    mul.s $f7, $f2, $f12
    mul.s $f2, $f11, $f12
    mul.s $f2, $f10, $f2
    lwc1 $f9, 0x34(a1)
    adda.s $f1, $f2
    lwc1 $f8, 0x30(a1)
    madd.s $f2, $f9, $f3
    adda.s $f1, $f2
    madd.s $f2, $f8, $f4
    adda.s $f1, $f2
    msub.s $f2, $f10, $f5
    adda.s $f1, $f2
    msub.s $f2, $f8, $f6
    adda.s $f1, $f2
    msub.s $f1, $f9, $f7
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x38(a0)
    sw v1, 0x3C(a0)
L000D7E9C:
    jr ra
    nop
}
#pragma schedule on

