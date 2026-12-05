/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0039B510(void);
#pragma schedule off
extern "C" asm void func_0039B210(void) {
    addiu sp, sp, -0x40
    addiu v1, zero, -0x1
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a1, zero
    lw a0, 0x0(a1)
    bne a0, v1, L0039B264
    mov.s $f20, $f12
    lwc1 $f3, 0x4(s0)
    lwc1 $f2, 0x8(s0)
    lwc1 $f1, 0xC(s0)
    lwc1 $f0, 0x10(s0)
    swc1 $f3, 0x0(s1)
    swc1 $f2, 0x4(s1)
    swc1 $f1, 0x8(s1)
    swc1 $f0, 0xC(s1)
L0039B25C:
    b L0039B374
    ld ra, 0x30(sp)
L0039B264:
    jal func_0039B510
    daddu a0, s0, zero
    lwc1 $f2, 0x4(s0)
    lui v1, 0x3F80
    mtc1 v1, $f5
    addiu a2, s0, 0xC
    lwc1 $f1, 0x34(s0)
    addiu a1, s0, 0x1C
    lui v1, 0x3F7F
    ori v1, v1, 0xFF58
    lwc1 $f4, 0x38(s0)
    sub.s $f2, $f20, $f2
    mul.s $f6, $f1, $f2
    mtc1 v1, $f0
    nop
    c.lt.s $f4, $f0
    bc1t L0039B300
    sub.s $f7, $f5, $f6
L0039B2AC:
    lwc1 $f0, 0x0(a1)
    lwc1 $f1, 0x0(a2)
    mula.s $f0, $f6
    madd.s $f0, $f1, $f7
    swc1 $f0, 0x0(s1)
    lwc1 $f0, 0x4(a1)
    lwc1 $f1, 0x4(a2)
    mula.s $f0, $f6
    madd.s $f0, $f1, $f7
    swc1 $f0, 0x4(s1)
    lwc1 $f0, 0x8(a1)
    lwc1 $f1, 0x8(a2)
    mula.s $f0, $f6
    madd.s $f0, $f1, $f7
    swc1 $f0, 0x8(s1)
    lwc1 $f0, 0xC(a1)
    lwc1 $f1, 0xC(a2)
    mula.s $f0, $f6
    madd.s $f0, $f1, $f7
    b L0039B25C
    swc1 $f0, 0xC(s1)
L0039B300:
    add.s $f0, $f5, $f4
    lui v1, 0x4035
    ori a0, v1, 0x4F3
    lui v1, 0x4000
    sqrt.s $f0, $f0
    div.s $f2, $f5, $f0
    mtc1 v1, $f3
    mtc1 zero, $f0
    mtc1 a0, $f1
    nop
    adda.s $f0, $f3
    msub.s $f1, $f1, $f2
    mul.s $f1, $f1, $f6
    adda.s $f0, $f6
    sub.s $f0, $f5, $f1
    mul.s $f2, $f7, $f0
    neg.s $f0, $f1
    madd.s $f1, $f0, $f7
    mul.s $f0, $f3, $f2
    mul.s $f0, $f0, $f1
    mula.s $f1, $f1
    madda.s $f2, $f2
    madd.s $f0, $f4, $f0
    sqrt.s $f0, $f0
    div.s $f0, $f5, $f0
    nop
    mul.s $f7, $f2, $f0
    b L0039B2AC
    mul.s $f6, $f1, $f0
L0039B374:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

