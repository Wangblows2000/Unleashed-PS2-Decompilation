/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00412620(void) {
    lw v1, 0x1B4(a0)
    bnel v1, zero, L0041266C
    lwc1 $f1, 0x224(a0)
    lwc1 $f0, 0x22C(a0)
    lwc1 $f1, 0x224(a0)
    c.lt.s $f1, $f0
    bc1t L00412648
    nop
    b L00412660
    swc1 $f0, 0x224(a0)
L00412648:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L00412710
    nop
    swc1 $f0, 0x224(a0)
L00412660:
    b L00412710
    nop
    lwc1 $f1, 0x224(a0)
L0041266C:
    lwc1 $f0, 0x22C(a0)
    c.lt.s $f1, $f0
    bc1t L004126B8
    nop
    mtc1 zero, $f0
    nop
    c.le.s $f12, $f0
    bc1t L004126B8
    nop
    lwc1 $f1, 0x21C(a0)
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    add.s $f0, $f1, $f0
    swc1 $f0, 0x21C(a0)
    swc1 $f12, 0x224(a0)
    swc1 $f12, 0x220(a0)
    b L00412710
    sw zero, 0x230(a0)
L004126B8:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L00412710
    nop
    c.lt.s $f12, $f0
    bc1f L00412710
    nop
    lui v1, 0x3F80
    mtc1 v1, $f1
    nop
    add.s $f0, $f1, $f12
    lwc1 $f2, 0x21C(a0)
    sub.s $f1, $f2, $f1
    swc1 $f1, 0x21C(a0)
    lwc1 $f1, 0x22C(a0)
    add.s $f1, $f1, $f12
    swc1 $f1, 0x224(a0)
    swc1 $f0, 0x220(a0)
    lw v1, 0x234(a0)
    addiu v1, v1, -0x1
    sw v1, 0x230(a0)
L00412710:
    jr ra
    nop
}
#pragma schedule on

