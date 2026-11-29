/* ASM FALLBACK: C attempts did not reproduce the original (register choice and retained dead delay-slot duplicate in limit select) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_003B4B80(void) {
    lwc1 $f1, 0xB08(a0)
    lwc1 $f0, 0xB1C(a0)
    lwc1 $f2, 0xB0C(a0)
    sub.s $f0, $f0, $f1
    c.le.s $f2, $f0
    bc1tl L003B4BA4
    sub.s $f2, $f1, $f2
    mov.s $f2, $f0
    sub.s $f2, $f1, $f2
L003B4BA4:
    lwc1 $f1, 0xB20(a0)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L003B4C3C
    daddu v0, zero, zero
    nop
    nop
    div.s $f1, $f2, $f1
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003B4BF4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v0, $f0
    b L003B4C0C
    lbu v1, -0x62B8(gp)
    sub.s $f0, $f1, $f0
L003B4BF4:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    or v0, v0, v1
    lbu v1, -0x62B8(gp)
L003B4C0C:
    beql v1, zero, L003B4C20
    lw v1, 0xAFC(a0)
    b L003B4C20
    lw v1, 0xAF4(a0)
    lw v1, 0xAFC(a0)
L003B4C20:
    sltu at, v1, v0
    beqz at, L003B4C3C
    nop
    daddu v0, v1, zero
    b L003B4C3C
    nop
    daddu v0, zero, zero
L003B4C3C:
    jr ra
    nop
}
#pragma schedule on

