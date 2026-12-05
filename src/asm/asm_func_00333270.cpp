/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00333270(void) {
    lui v0, 0x88
    lw v1, -0x84C(v0)
    lui v0, 0x88
    sltiu at, v1, 0x7
    beqz at, L00333608
    lw v0, -0x844(v0)
    lui a0, 0x7D
    sll v1, v1, 2
    addiu a0, a0, 0x5110
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    addiu v1, zero, 0x4
    beql v0, v1, L00333314
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x3
    beql v0, v1, L00333308
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x2
    beql v0, v1, L003332FC
    lui v0, 0x43D2
    addiu v1, zero, 0x1
    beql v0, v1, L003332F0
    lui v0, 0x43D2
    beql v0, zero, L003332E4
    lui v0, 0x43B4
    b L00333608
    nop
L003332E4:
    mtc1 v0, $f0
    b L0033360C
    nop
L003332F0:
    mtc1 v0, $f0
    b L0033360C
    nop
L003332FC:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333308:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
L00333314:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
    addiu v1, zero, 0x4
    beql v0, v1, L00333390
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x3
    beql v0, v1, L00333384
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x2
    beql v0, v1, L00333378
    lui v0, 0x43F0
    addiu v1, zero, 0x1
    beql v0, v1, L0033336C
    lui v0, 0x4407
    beql v0, zero, L00333360
    lui v0, 0x43B4
    b L00333608
    nop
L00333360:
    mtc1 v0, $f0
    b L0033360C
    nop
L0033336C:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333378:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333384:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
L00333390:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
    addiu v1, zero, 0x4
    beql v0, v1, L0033340C
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x3
    beql v0, v1, L00333400
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x2
    beql v0, v1, L003333F4
    lui v0, 0x4407
    addiu v1, zero, 0x1
    beql v0, v1, L003333E8
    lui v0, 0x43B4
    beql v0, zero, L003333DC
    lui v0, 0x43F0
    b L00333608
    nop
L003333DC:
    mtc1 v0, $f0
    b L0033360C
    nop
L003333E8:
    mtc1 v0, $f0
    b L0033360C
    nop
L003333F4:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333400:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
L0033340C:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
    addiu v1, zero, 0x4
    beql v0, v1, L00333488
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x3
    beql v0, v1, L0033347C
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x2
    beql v0, v1, L00333470
    lui v0, 0x4407
    addiu v1, zero, 0x1
    beql v0, v1, L00333464
    lui v0, 0x4407
    beql v0, zero, L00333458
    lui v0, 0x4407
    b L00333608
    nop
L00333458:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333464:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333470:
    mtc1 v0, $f0
    b L0033360C
    nop
L0033347C:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
L00333488:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
    addiu v1, zero, 0x4
    beql v0, v1, L00333504
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x3
    beql v0, v1, L003334F8
    lui v0, 0x4416
    addiu v1, zero, 0x2
    beql v0, v1, L003334EC
    lui v0, 0x43D2
    addiu v1, zero, 0x1
    beql v0, v1, L003334E0
    lui v0, 0x4407
    beql v0, zero, L003334D4
    lui v0, 0x43F0
    b L00333608
    nop
L003334D4:
    mtc1 v0, $f0
    b L0033360C
    nop
L003334E0:
    mtc1 v0, $f0
    b L0033360C
    nop
L003334EC:
    mtc1 v0, $f0
    b L0033360C
    nop
L003334F8:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333504:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
    addiu v1, zero, 0x4
    beql v0, v1, L00333580
    addiu v0, zero, 0xDD4
    addiu v1, zero, 0x3
    beql v0, v1, L00333574
    lui v0, 0x4407
    addiu v1, zero, 0x2
    beql v0, v1, L00333568
    lui v0, 0x43B4
    addiu v1, zero, 0x1
    beql v0, v1, L0033355C
    lui v0, 0x43D2
    beql v0, zero, L00333550
    lui v0, 0x43D2
    b L00333608
    nop
L00333550:
    mtc1 v0, $f0
    b L0033360C
    nop
L0033355C:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333568:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333574:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333580:
    mtc1 v0, $f0
    b L0033360C
    cvt.s.w $f0, $f0
    addiu v1, zero, 0x4
    beql v0, v1, L003335FC
    lui v0, 0x4425
    addiu v1, zero, 0x3
    beql v0, v1, L003335F0
    lui v0, 0x4407
    addiu v1, zero, 0x2
    beql v0, v1, L003335E4
    lui v0, 0x43D2
    addiu v1, zero, 0x1
    beql v0, v1, L003335D8
    lui v0, 0x43F0
    beql v0, zero, L003335CC
    lui v0, 0x43D2
    b L00333608
    nop
L003335CC:
    mtc1 v0, $f0
    b L0033360C
    nop
L003335D8:
    mtc1 v0, $f0
    b L0033360C
    nop
L003335E4:
    mtc1 v0, $f0
    b L0033360C
    nop
L003335F0:
    mtc1 v0, $f0
    b L0033360C
    nop
L003335FC:
    mtc1 v0, $f0
    b L0033360C
    nop
L00333608:
    mtc1 zero, $f0
L0033360C:
    jr ra
    nop
}
#pragma schedule on

