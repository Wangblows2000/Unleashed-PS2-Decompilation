/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_002105C0(void) {
    lwc1 $f8, 0x4(a2)
    lwc1 $f7, 0x0(a2)
    lwc1 $f6, 0x8(a2)
    mula.s $f8, $f8
    madda.s $f7, $f7
    madd.s $f0, $f6, $f6
    sqrt.s $f9, $f0
    lw v1, 0x10(a3)
    lui v0, 0x3F80
    lwc1 $f3, 0x14(v1)
    lwc1 $f4, 0x10(v1)
    lwc1 $f5, 0x18(v1)
    mula.s $f8, $f3
    madda.s $f7, $f4
    madd.s $f3, $f6, $f5
    div.s $f3, $f3, $f9
    lwc1 $f2, 0x44(a0)
    neg.s $f3, $f3
    lwc1 $f1, 0xC(v1)
    div.s $f2, $f2, $f3
    div.s $f2, $f2, $f9
    mtc1 v0, $f0
    nop
    sub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1fl L0021062C
    mov.s $f1, $f0
L0021062C:
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f1
    bc1tl L00210640
    mov.s $f3, $f1
L00210640:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    sub.s $f2, $f0, $f3
    lwc1 $f0, 0x0(t0)
    lwc1 $f1, 0x0(a1)
    mula.s $f3, $f0
    madd.s $f0, $f2, $f1
    swc1 $f0, 0x0(a1)
    lwc1 $f0, 0x4(t0)
    lwc1 $f1, 0x4(a1)
    mula.s $f3, $f0
    madd.s $f0, $f2, $f1
    swc1 $f0, 0x4(a1)
    lwc1 $f0, 0x8(t0)
    lwc1 $f1, 0x8(a1)
    mula.s $f3, $f0
    madd.s $f0, $f2, $f1
    swc1 $f0, 0x8(a1)
    lwc1 $f0, 0xC(t0)
    lwc1 $f1, 0xC(a1)
    mula.s $f3, $f0
    madd.s $f0, $f2, $f1
    swc1 $f0, 0xC(a1)
    lwc1 $f0, 0x20(a2)
    jr ra
    mul.s $f0, $f0, $f3
}
#pragma schedule on

