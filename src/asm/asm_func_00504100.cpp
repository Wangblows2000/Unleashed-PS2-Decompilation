/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00504100(void) {
    addiu sp, sp, -0x10
    lwc1 $f4, 0x0(a3)
    lwc1 $f3, 0x0(a2)
    lwc1 $f1, 0x0(t0)
    mula.s $f4, $f4
    madd.s $f2, $f3, $f3
    sqrt.s $f2, $f2
    mtc1 zero, $f0
    nop
    nop
    c.le.s $f2, $f1
    bc1fl L00504140
    lwc1 $f0, 0x0(t1)
    swc1 $f0, 0xC(sp)
    b L00504188
    swc1 $f0, 0x8(sp)
L00504140:
    c.lt.s $f2, $f0
    bc1tl L0050416C
    sub.s $f0, $f0, $f1
    nop
    nop
    div.s $f1, $f3, $f2
    div.s $f0, $f4, $f2
    nop
    swc1 $f1, 0x8(sp)
    b L00504188
    swc1 $f0, 0xC(sp)
L0050416C:
    sub.s $f1, $f2, $f1
    div.s $f0, $f1, $f0
    div.s $f0, $f0, $f2
    mul.s $f1, $f3, $f0
    mul.s $f0, $f4, $f0
    swc1 $f1, 0x8(sp)
    swc1 $f0, 0xC(sp)
L00504188:
    lwc1 $f1, 0x8(sp)
    lwc1 $f0, 0xC(sp)
    swc1 $f1, 0x0(a0)
    swc1 $f0, 0x4(a0)
    jr ra
    addiu sp, sp, 0x10
}
#pragma schedule on

