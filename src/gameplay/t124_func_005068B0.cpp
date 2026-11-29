/* ASM FALLBACK: 6 C attempts; register allocation differences remain */
#include "common.h"
#pragma schedule off
extern "C" asm void func_005068B0(void) {
    lw a2, 0xE8(a0)
    srl v1, a2, 24
    andi v1, v1, 0xFF
    bltzl v1, L005068D0
    srl a1, v1, 1
    mtc1 v1, f0
    b L005068E8
    cvt.s.w f3, f0
L005068D0:
    andi v1, v1, 0x1
    or a1, a1, v1
    mtc1 a1, f0
    nop
    cvt.s.w f3, f0
    add.s f3, f3, f3
L005068E8:
    srl v1, a2, 16
    andi v1, v1, 0xFF
    bltzl v1, L00506904
    srl a1, v1, 1
    mtc1 v1, f0
    b L0050691C
    cvt.s.w f2, f0
L00506904:
    andi v1, v1, 0x1
    or a1, a1, v1
    mtc1 a1, f0
    nop
    cvt.s.w f2, f0
    add.s f2, f2, f2
L0050691C:
    srl v1, a2, 8
    andi v1, v1, 0xFF
    bltzl v1, L00506938
    srl a1, v1, 1
    mtc1 v1, f0
    b L00506950
    cvt.s.w f1, f0
L00506938:
    andi v1, v1, 0x1
    or a1, a1, v1
    mtc1 a1, f0
    nop
    cvt.s.w f1, f0
    add.s f1, f1, f1
L00506950:
    lwc1 f0, -0x7E20(gp)
    lui v1, 0x4F00
    daddu a2, zero, zero
    lui t1, 0x8000
    addiu a1, zero, 0x3
    mul.s f7, f0, f2
    mul.s f6, f0, f1
    mul.s f8, f0, f3
    mtc1 zero, f2
    mtc1 v1, f1
    div a2, a1
L0050697C:
    mfhi v1
    beql v1, zero, L00506B1C
    addiu a2, a2, 0x1
    sll v1, a2, 1
    addu v1, v1, a2
    sll v1, v1, 2
    addu a3, a0, v1
    lw t2, 0xDC(a3)
    addiu v1, a3, 0xDC
    srl a3, t2, 24
    andi a3, a3, 0xFF
    bltzl a3, L005069BC
    srl t0, a3, 1
    mtc1 a3, f0
    b L005069D4
    cvt.s.w f5, f0
L005069BC:
    andi a3, a3, 0x1
    or t0, t0, a3
    mtc1 t0, f0
    nop
    cvt.s.w f5, f0
    add.s f5, f5, f5
L005069D4:
    srl a3, t2, 16
    andi a3, a3, 0xFF
    bltzl a3, L005069F0
    srl t0, a3, 1
    mtc1 a3, f0
    b L00506A08
    cvt.s.w f4, f0
L005069F0:
    andi a3, a3, 0x1
    or t0, t0, a3
    mtc1 t0, f0
    nop
    cvt.s.w f4, f0
    add.s f4, f4, f4
L00506A08:
    srl a3, t2, 8
    andi a3, a3, 0xFF
    bltzl a3, L00506A24
    srl t0, a3, 1
    mtc1 a3, f0
    b L00506A3C
    cvt.s.w f3, f0
L00506A24:
    andi a3, a3, 0x1
    or t0, t0, a3
    mtc1 t0, f0
    nop
    cvt.s.w f3, f0
    add.s f3, f3, f3
L00506A3C:
    sub.s f5, f5, f8
    c.lt.s f5, f2
    bc1fl L00506A54
    sub.s f4, f4, f7
    mov.s f5, f2
    sub.s f4, f4, f7
L00506A54:
    c.lt.s f4, f2
    bc1fl L00506A68
    sub.s f3, f3, f6
    mov.s f4, f2
    sub.s f3, f3, f6
L00506A68:
    c.lt.s f3, f2
    bc1f L00506A78
    nop
    mov.s f3, f2
L00506A78:
    c.le.s f1, f5
    bc1tl L00506A94
    sub.s f0, f5, f1
    cvt.w.s f0, f5
    mfc1 a3, f0
    b L00506AA4
    nop
L00506A94:
    cvt.w.s f0, f0
    mfc1 a3, f0
    nop
    or a3, a3, t1
L00506AA4:
    c.le.s f1, f4
    bc1t L00506AC0
    sll t0, a3, 24
    cvt.w.s f0, f4
    mfc1 a3, f0
    b L00506AD4
    nop
L00506AC0:
    sub.s f0, f4, f1
    cvt.w.s f0, f0
    mfc1 a3, f0
    nop
    or a3, a3, t1
L00506AD4:
    c.le.s f1, f3
    sll a3, a3, 16
    bc1t L00506AF4
    or t0, t0, a3
    cvt.w.s f0, f3
    mfc1 a3, f0
    b L00506B0C
    sll a3, a3, 8
L00506AF4:
    sub.s f0, f3, f1
    cvt.w.s f0, f0
    mfc1 a3, f0
    nop
    or a3, a3, t1
    sll a3, a3, 8
L00506B0C:
    or a3, a3, t0
    ori a3, a3, 0xFF
    sw a3, 0x0(v1)
    addiu a2, a2, 0x1
L00506B1C:
    slti v1, a2, 0xC
    bnel v1, zero, L0050697C
    div a2, a1
    lw a1, 0xE8(a0)
    addiu v1, zero, -0x100
    and v1, a1, v1
    bnez v1, L00506B40
    nop
    sw zero, 0x164(a0)
L00506B40:
    jr ra
    nop
}
