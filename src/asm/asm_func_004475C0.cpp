/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004475C0(void) {
    addiu sp, sp, -0x100
    lui v0, 0x85
    sd ra, 0x40(sp)
    addiu v0, v0, -0x5D40
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0xF0
    jal func_001F94C0
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lwc1 $f1, 0x78(s2)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L00447648
    daddu s0, zero, zero
    lui v0, 0x43B4
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    swc1 $f0, 0x78(s2)
L00447648:
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xF0
    jal func_000DB420
    addiu a2, s2, 0x10
    lui v0, 0x85
    daddu a1, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    sw v0, 0xCC(sp)
    jal func_000ED2F0
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xE0
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xE0
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    jal func_001F93C0
    sw zero, 0xE4(sp)
    addiu a0, sp, 0x80
    addiu a1, sp, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    jal func_001F93B0
    sw v0, 0x9C(sp)
    lwc1 $f1, -0x79A4(gp)
    c.lt.s $f0, $f1
    bc1fl L004476F0
    lwc1 $f12, 0xE0(sp)
    lui v0, 0x3F80
    sw zero, 0xE4(sp)
    sw v0, 0xE8(sp)
    sw zero, 0xE0(sp)
    lwc1 $f12, 0xE0(sp)
L004476F0:
    jal func_0067B4B8
    lwc1 $f13, 0xE8(sp)
    lwc1 $f2, -0x7870(gp)
    lui v0, 0x3BB4
    mtc1 v0, $f1
    addiu a0, sp, 0x70
    addiu a1, sp, 0xD0
    addiu a2, s2, 0x30
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    jal func_000DB420
    mul.s $f20, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xD0
    sw v0, 0x7C(sp)
    jal func_001F93C0
    sw zero, 0xD4(sp)
    addiu a0, sp, 0x50
    addiu a1, sp, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    jal func_001F93B0
    sw v0, 0x6C(sp)
    lwc1 $f1, -0x79A4(gp)
    c.lt.s $f0, $f1
    bc1fl L0044778C
    lwc1 $f12, 0xD0(sp)
    lui v0, 0x3F80
    sw zero, 0xD4(sp)
    sw v0, 0xD8(sp)
    sw zero, 0xD0(sp)
    lwc1 $f12, 0xD0(sp)
L0044778C:
    jal func_0067B4B8
    lwc1 $f13, 0xD8(sp)
    lwc1 $f3, -0x7870(gp)
    lui v0, 0x3BB4
    mtc1 v0, $f2
    mtc1 zero, $f1
    nop
    mul.s $f0, $f3, $f0
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    mul.s $f0, $f2, $f0
    sub.s $f20, $f20, $f0
    c.lt.s $f20, $f1
    bc1fl L004477DC
    lwc1 $f5, 0x78(s2)
    lui v0, 0x43B4
    mtc1 v0, $f0
    nop
    add.s $f20, $f20, $f0
    lwc1 $f5, 0x78(s2)
L004477DC:
    c.le.s $f20, $f5
    bc1tl L00447870
    sub.s $f2, $f5, $f20
    sub.s $f4, $f20, $f5
    lui v0, 0x4334
    mtc1 v0, $f6
    nop
    c.le.s $f4, $f6
    bc1tl L0044783C
    lwc1 $f2, -0x7998(gp)
    lui v0, 0x43B4
    mtc1 v0, $f3
    nop
    sub.s $f2, $f3, $f4
    mtc1 zero, $f0
    lwc1 $f1, -0x7998(gp)
    adda.s $f0, $f5
    msub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L004478F0
    swc1 $f1, 0x78(s2)
    add.s $f0, $f1, $f3
    b L004478F0
    swc1 $f0, 0x78(s2)
L0044783C:
    lui v0, 0x43B4
    mtc1 zero, $f1
    nop
    adda.s $f1, $f5
    madd.s $f1, $f2, $f4
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L004478F0
    swc1 $f1, 0x78(s2)
    sub.s $f0, $f1, $f0
    b L004478F0
    swc1 $f0, 0x78(s2)
L00447870:
    lui v0, 0x4334
    mtc1 v0, $f6
    nop
    c.le.s $f2, $f6
    bc1tl L004478C0
    lwc1 $f1, -0x7998(gp)
    lui v0, 0x43B4
    mtc1 v0, $f3
    nop
    sub.s $f2, $f3, $f2
    mtc1 zero, $f0
    lwc1 $f1, -0x7998(gp)
    adda.s $f0, $f5
    madd.s $f0, $f1, $f2
    c.lt.s $f0, $f3
    bc1t L004478F0
    swc1 $f0, 0x78(s2)
    sub.s $f0, $f0, $f3
    b L004478F0
    swc1 $f0, 0x78(s2)
L004478C0:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f5
    msub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L004478F0
    swc1 $f1, 0x78(s2)
    lui v0, 0x43B4
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    swc1 $f0, 0x78(s2)
L004478F0:
    lwc1 $f1, 0x78(s2)
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    sub.s $f1, $f20, $f1
    abs.s $f1, $f1
    c.le.s $f1, $f0
    bc1fl L0044791C
    lwc1 $f1, 0x78(s2)
    addiu s0, zero, 0x1
    lwc1 $f1, 0x78(s2)
L0044791C:
    c.le.s $f1, $f6
    bc1t L0044793C
    nop
    lui v0, 0x43B4
    mtc1 v0, $f0
    nop
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x78(s2)
L0044793C:
    lui v1, 0x85
    daddu v0, s0, zero
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

