/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001F8830(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_002384E0(void);
extern "C" void func_00238560(void);
extern "C" void func_00238B10(void);
extern "C" void func_00446580(void);
extern "C" void func_00447330(void);
extern "C" void func_004473B0(void);
extern "C" void func_00518040(void);
extern "C" void func_00520D60(void);
#pragma schedule off
extern "C" asm void func_00446070(void) {
    addiu sp, sp, -0x140
    lui v0, 0x85
    sd ra, 0x20(sp)
    addiu v0, v0, -0x5D40
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    sw zero, 0x0(a0)
    daddu s0, a1, zero
    sw zero, 0x4(a0)
    addiu a1, s0, 0x20
    sw v0, 0x1C(a0)
    jal func_001F9760
    addiu a0, s1, 0x10
    lui v0, 0x85
    addiu a0, s1, 0x30
    addiu v0, v0, -0x5D40
    sw v0, 0x2C(s1)
    sw zero, 0x20(s1)
    sw zero, 0x24(s1)
    sw zero, 0x28(s1)
    jal func_001F94C0
    sw v0, 0x3C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x40
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x50
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5C(s1)
    lw v1, 0x40(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x90
    addiu a1, s0, 0x30
    sw v1, 0x80(s1)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x84(s1)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x88(s1)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0x8C(s1)
    jal func_001F9760
    sw v0, 0x9C(s1)
    sw zero, 0xA4(s1)
    addiu v0, zero, 0x1
    sw zero, 0xA8(s1)
    sw zero, 0xAC(s1)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0xB8(s1)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0xBC(s1)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0xC0(s1)
    sw v0, 0xEC(s1)
    sw zero, 0xF0(s1)
    lw a1, 0x0(s0)
    jal func_00446580
    daddu a0, s1, zero
    beql v0, zero, L00446410
    daddu v0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x12C(sp)
    lw a0, 0x0(s1)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_00238B10
    addiu a1, s1, 0x90
    addiu a1, s1, 0x10
    addiu a0, sp, 0xB0
    swc1 $f0, 0xA0(s1)
    jal func_000DB420
    daddu a2, a1, zero
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    mtc1 v0, $f12
    lw a0, 0x0(s1)
    jal func_00238B10
    addiu a1, s1, 0x10
    swc1 $f0, 0x74(s1)
    jal func_00447330
    daddu a0, s1, zero
    swc1 $f0, 0x70(s1)
    lwc1 $f1, 0x70(s1)
    lwc1 $f2, 0xBC(s1)
    abs.s $f0, $f1
    c.lt.s $f0, $f2
    bc1fl L00446238
    daddu a0, s1, zero
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L0044622C
    lwc1 $f0, 0xA0(s1)
    lwc1 $f0, 0xA0(s1)
    sub.s $f0, $f0, $f2
    b L00446234
    swc1 $f0, 0x74(s1)
L0044622C:
    add.s $f0, $f0, $f2
    swc1 $f0, 0x74(s1)
L00446234:
    daddu a0, s1, zero
L00446238:
    jal func_004473B0
    nop
    addiu v1, zero, 0x1
    bne v0, v1, L00446254
    sw v0, 0x7C(s1)
    lui v0, 0x4334
    sw v0, 0x78(s1)
L00446254:
    lw a0, 0x0(s1)
    lwc1 $f12, 0x74(s1)
    addiu a1, s1, 0x10
    addiu a2, s1, 0x50
    jal func_002384E0
    addiu a3, sp, 0x120
    lwc1 $f1, 0x74(s1)
    lw a0, 0x0(s1)
    lwc1 $f0, -0x7B04(gp)
    addiu a1, sp, 0x130
    jal func_00238560
    add.s $f12, $f0, $f1
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x130
    jal func_000ED2F0
    addiu a2, s1, 0x10
    addiu a0, sp, 0x90
    addiu a1, s1, 0x30
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x30
    sw v0, 0x9C(sp)
    addiu a2, s1, 0x50
    jal func_001F9310
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x70
    addiu a1, s1, 0x40
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x40
    sw v0, 0x7C(sp)
    jal func_001F93C0
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x50
    addiu a1, s1, 0x40
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, s1, 0x40
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    jal func_001F93B0
    sw v0, 0x6C(sp)
    lwc1 $f1, -0x7B04(gp)
    c.lt.s $f0, $f1
    bc1f L00446338
    nop
    sw zero, 0x44(s1)
    lui v0, 0x3F80
    sw zero, 0x40(s1)
    sw v0, 0x48(s1)
L00446338:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    lwc1 $f1, -0x7AC0(gp)
    sw v0, 0x13C(sp)
    lwc1 $f2, 0x38(s1)
    lwc1 $f0, 0x30(s1)
    sw v0, 0x11C(sp)
    swc1 $f0, 0x110(sp)
    swc1 $f2, 0x118(sp)
    sw zero, 0x114(sp)
    lwc1 $f0, 0x78(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_00520D60
    addiu a0, sp, 0xC0
    addiu a0, sp, 0x110
    addiu a1, sp, 0xC0
    jal func_00518040
    daddu a2, a0, zero
    lui a1, 0x89
    addiu a0, sp, 0x40
    addiu a1, a1, 0x7B40
    jal func_001F8BE0
    addiu a2, s1, 0x50
    lwc1 $f0, 0x40(sp)
    lui a1, 0x89
    addiu a0, sp, 0x30
    addiu a1, a1, 0x7B20
    addiu a2, sp, 0x110
    swc1 $f0, 0x60(s1)
    lwc1 $f0, 0x44(sp)
    swc1 $f0, 0x64(s1)
    lwc1 $f0, 0x48(sp)
    swc1 $f0, 0x68(s1)
    lwc1 $f0, 0x4C(sp)
    jal func_001F8BE0
    swc1 $f0, 0x6C(s1)
    lwc1 $f0, 0x38(sp)
    addiu a0, s1, 0x60
    lwc1 $f2, 0x30(sp)
    addiu a1, sp, 0x100
    lwc1 $f1, 0x34(sp)
    swc1 $f0, 0x108(sp)
    lwc1 $f0, 0x3C(sp)
    swc1 $f2, 0x100(sp)
    swc1 $f1, 0x104(sp)
    jal func_001F8830
    swc1 $f0, 0x10C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    daddu v0, s1, zero
L00446410:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

