/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_005189D0(void);
#pragma schedule off
extern "C" asm void func_00517030(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a1, zero
    lwc1 $f2, 0x0(a1)
    lwc1 $f1, 0x4(a1)
    lwc1 $f0, 0x8(a1)
    mula.s $f2, $f2
    madda.s $f1, $f1
    madd.s $f20, $f0, $f0
    sqrt.s $f20, $f20
    lui v0, 0x4622
    ori v0, v0, 0xF983
    addiu a1, sp, 0x4C
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_005189D0
    addiu a2, sp, 0x48
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L005170FC
    swc1 $f0, 0x0(s1)
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    div.s $f2, $f0, $f20
    lwc1 $f1, 0x4C(sp)
    lwc1 $f0, 0x0(s0)
    mul.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x0(s1)
    lwc1 $f1, 0x4C(sp)
    lwc1 $f0, 0x4(s0)
    mul.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x4(s1)
    lwc1 $f0, 0x8(s0)
    lwc1 $f1, 0x4C(sp)
    mul.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x8(s1)
    lwc1 $f0, 0x48(sp)
    b L0051710C
    swc1 $f0, 0xC(s1)
L005170FC:
    swc1 $f0, 0x4(s1)
    swc1 $f0, 0x8(s1)
    lwc1 $f0, 0x48(sp)
    swc1 $f0, 0xC(s1)
L0051710C:
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

