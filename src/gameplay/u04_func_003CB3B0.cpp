/* ASM FALLBACK: multiply-add contraction differs from C (adda with zero accumulator) */
#include "common.h"
#pragma schedule off
extern int D_00871D64;
extern int D_00871DB0;
extern int D_00871DB4;
extern "C" asm void func_003CB3B0(void) {
    lwc1 $f2, D_00871DB0
    lw v0, 0xB8C(a0)
    lwc1 $f0, D_00871D64
    lwc1 $f1, D_00871DB4
    mul.s $f5, $f2, $f0
    bltz v0, L1
    mul.s $f4, $f1, $f0
    mtc1 v0, $f0
    b L2
    cvt.s.w $f3, $f0
L1:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop 
    cvt.s.w $f3, $f0
    add.s $f3, $f3, $f3
L2:
    lwc1 $f0, 0xC2C(a0)
    lui v0, 0x42C8
    mtc1 v0, $f1
    mtc1 zero, $f2
    div.s $f0, $f0, $f1
    adda.s $f2, $f4
    madd.s $f2, $f5, $f3
    nop 
    nop 
    jr ra
    mul.s $f0, $f2, $f0
}
