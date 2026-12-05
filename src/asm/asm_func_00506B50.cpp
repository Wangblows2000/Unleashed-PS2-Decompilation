/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00506B50(void) {
    lbu v0, 0x8C(a0)
    bltzl v0, L00506B68
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00506B80
    cvt.s.w $f1, $f0
L00506B68:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00506B80:
    lwc1 $f0, -0x7E1C(gp)
    lui v0, 0x4F00
    daddu t0, zero, zero
    lui a1, 0x8000
    addiu v1, zero, -0x100
    mul.s $f2, $f1, $f0
    mtc1 v0, $f1
    sll v0, t0, 2
L00506BA0:
    addu v0, v0, t0
    sll v0, v0, 2
    addu v0, a0, v0
    addiu a3, v0, 0x8C
    lbu v0, 0x8C(v0)
    bltzl v0, L00506BC8
    srl a2, v0, 1
    mtc1 v0, $f0
    b L00506BE0
    cvt.s.w $f0, $f0
L00506BC8:
    andi v0, v0, 0x1
    or a2, a2, v0
    mtc1 a2, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00506BE0:
    sub.s $f9, $f0, $f2
    c.le.s $f1, $f9
    bc1tl L00506C00
    sub.s $f0, $f9, $f1
    cvt.w.s $f0, $f9
    mfc1 v0, $f0
    b L00506C14
    or v0, v0, v1
L00506C00:
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    or v0, v0, a1
    or v0, v0, v1
L00506C14:
    addiu t0, t0, 0x1
    sw v0, 0x0(a3)
    slti v0, t0, 0x4
    bnel v0, zero, L00506BA0
    sll v0, t0, 2
    lw a2, 0xE8(a0)
    and a1, a2, v1
    beqz a1, L00506EAC
    nop
    srl v0, a2, 24
    andi v0, v0, 0xFF
    bltzl v0, L00506C54
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00506C6C
    cvt.s.w $f3, $f0
L00506C54:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f3, $f0
    add.s $f3, $f3, $f3
L00506C6C:
    srl v0, a2, 16
    andi v0, v0, 0xFF
    bltzl v0, L00506C88
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00506CA0
    cvt.s.w $f2, $f0
L00506C88:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L00506CA0:
    srl v0, a2, 8
    andi v0, v0, 0xFF
    bltzl v0, L00506CBC
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00506CD4
    cvt.s.w $f1, $f0
L00506CBC:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00506CD4:
    lwc1 $f0, -0x7E20(gp)
    lui v0, 0x4F00
    daddu a2, zero, zero
    lui t1, 0x8000
    addiu v1, zero, 0x3
    mul.s $f7, $f0, $f2
    mul.s $f6, $f0, $f1
    mul.s $f8, $f0, $f3
    mtc1 zero, $f2
    mtc1 v0, $f1
    div a2, v1
L00506D00:
    mfhi v0
    beql v0, zero, L00506EA0
    addiu a2, a2, 0x1
    sll v0, a2, 1
    addu v0, v0, a2
    sll v0, v0, 2
    addu a3, a0, v0
    lw t2, 0xDC(a3)
    addiu v0, a3, 0xDC
    srl a3, t2, 24
    andi a3, a3, 0xFF
    bltzl a3, L00506D40
    srl t0, a3, 1
    mtc1 a3, $f0
    b L00506D58
    cvt.s.w $f5, $f0
L00506D40:
    andi a3, a3, 0x1
    or t0, t0, a3
    mtc1 t0, $f0
    nop
    cvt.s.w $f5, $f0
    add.s $f5, $f5, $f5
L00506D58:
    srl a3, t2, 16
    andi a3, a3, 0xFF
    bltzl a3, L00506D74
    srl t0, a3, 1
    mtc1 a3, $f0
    b L00506D8C
    cvt.s.w $f4, $f0
L00506D74:
    andi a3, a3, 0x1
    or t0, t0, a3
    mtc1 t0, $f0
    nop
    cvt.s.w $f4, $f0
    add.s $f4, $f4, $f4
L00506D8C:
    srl a3, t2, 8
    andi a3, a3, 0xFF
    bltzl a3, L00506DA8
    srl t0, a3, 1
    mtc1 a3, $f0
    b L00506DC0
    cvt.s.w $f3, $f0
L00506DA8:
    andi a3, a3, 0x1
    or t0, t0, a3
    mtc1 t0, $f0
    nop
    cvt.s.w $f3, $f0
    add.s $f3, $f3, $f3
L00506DC0:
    sub.s $f5, $f5, $f8
    c.lt.s $f5, $f2
    bc1fl L00506DD8
    sub.s $f4, $f4, $f7
    mov.s $f5, $f2
    sub.s $f4, $f4, $f7
L00506DD8:
    c.lt.s $f4, $f2
    bc1fl L00506DEC
    sub.s $f3, $f3, $f6
    mov.s $f4, $f2
    sub.s $f3, $f3, $f6
L00506DEC:
    c.lt.s $f3, $f2
    bc1f L00506DFC
    nop
    mov.s $f3, $f2
L00506DFC:
    c.le.s $f1, $f5
    bc1tl L00506E18
    sub.s $f0, $f5, $f1
    cvt.w.s $f0, $f5
    mfc1 a3, $f0
    b L00506E28
    nop
L00506E18:
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, t1
L00506E28:
    c.le.s $f1, $f4
    bc1t L00506E44
    sll t0, a3, 24
    cvt.w.s $f0, $f4
    mfc1 a3, $f0
    b L00506E58
    nop
L00506E44:
    sub.s $f0, $f4, $f1
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, t1
L00506E58:
    c.le.s $f1, $f3
    sll a3, a3, 16
    bc1t L00506E78
    or t0, t0, a3
    cvt.w.s $f0, $f3
    mfc1 a3, $f0
    b L00506E90
    sll a3, a3, 8
L00506E78:
    sub.s $f0, $f3, $f1
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, t1
    sll a3, a3, 8
L00506E90:
    or a3, a3, t0
    ori a3, a3, 0xFF
    sw a3, 0x0(v0)
    addiu a2, a2, 0x1
L00506EA0:
    slti v0, a2, 0xC
    bnel v0, zero, L00506D00
    div a2, v1
L00506EAC:
    bnel a1, zero, L00506ED8
    daddu v0, zero, zero
    mtc1 zero, $f0
    nop
    c.le.s $f9, $f0
    bc1f L00506ED4
    nop
    sw zero, 0x168(a0)
    b L00506ED8
    addiu v0, zero, 0x1
L00506ED4:
    daddu v0, zero, zero
L00506ED8:
    jr ra
    nop
}
#pragma schedule on

