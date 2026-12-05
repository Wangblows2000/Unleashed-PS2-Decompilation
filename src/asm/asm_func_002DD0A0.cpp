/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F68B0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00238420(void);
extern "C" void func_00238480(void);
extern "C" void func_002384D0(void);
extern "C" void func_002385B0(void);
extern "C" void func_00299DC0(void);
extern "C" void func_002DC5F0(void);
extern "C" void func_003BAB40(void);
extern "C" void func_0067A730(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00688688(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_002DD0A0(void) {
    addiu sp, sp, -0x3D0
    sd ra, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_001640A0
    daddu a0, s3, zero
    lw a0, -0x5028(gp)
    mov.s $f23, $f0
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    lw a0, -0x5028(gp)
    sltu s0, zero, v0
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x3B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3BC(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    sw zero, 0x3A0(sp)
    sw v0, 0x2BC(sp)
    sw v0, 0x3AC(sp)
    lw v0, -0x5028(gp)
    sw zero, 0x3A4(sp)
    sw zero, 0x3A8(sp)
    addiu a1, v0, 0xD0
    jal func_000ED2F0
    addiu a2, v0, 0xE0
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2A0
    jal func_0016F6F0
    mov.s $f12, $f23
    lwc1 $f12, -0x67B8(gp)
    addiu a0, sp, 0x390
    jal func_0016F6D0
    addiu a1, sp, 0x290
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(sp)
    jal func_001F93A0
    sw v0, 0x2AC(sp)
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1f L002DD220
    mov.s $f20, $f0
    lwc1 $f2, -0x67B4(gp)
    c.lt.s $f0, $f2
    bc1fl L002DD1F0
    lwc1 $f1, -0x67B0(gp)
    lui v0, 0x3F80
    addiu a0, sp, 0x390
    mtc1 v0, $f1
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    jal func_001F94D0
    mul.s $f12, $f0, $f2
    lwc1 $f1, -0x67B0(gp)
L002DD1F0:
    c.lt.s $f1, $f20
    bc1f L002DD220
    nop
    lui v0, 0x3F80
    addiu a0, sp, 0x390
    mtc1 v0, $f0
    nop
    div.s $f0, $f0, $f20
    nop
    nop
    jal func_001F94D0
    mul.s $f12, $f0, $f1
L002DD220:
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x38C(sp)
    lui v0, 0x85
    sw zero, 0x360(sp)
    addiu v0, v0, 0x998
    sw v0, 0x36C(sp)
    addiu v0, sp, 0x380
    beqz s2, L002DD264
    sw v0, 0x370(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x360
L002DD264:
    lw a2, 0x370(sp)
    addiu a0, sp, 0x280
    jal func_000DB420
    addiu a1, sp, 0x380
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x28C(sp)
    mov.s $f20, $f0
    jal func_001F93A0
    addiu a0, sp, 0x380
    c.lt.s $f20, $f0
    bc1fl L002DD2A4
    addiu a2, sp, 0x390
    addiu a2, sp, 0x380
L002DD2A4:
    addiu a0, sp, 0x270
    jal func_000DB420
    addiu a1, sp, 0x3A0
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, -0x59D0
    sw v0, 0x36C(sp)
    addiu a0, sp, 0x260
    sw v1, 0x27C(sp)
    addiu a1, sp, 0x3B0
    sw v1, 0x38C(sp)
    addiu a2, s3, 0xF0
    jal func_000ED2F0
    sw v1, 0x39C(sp)
    lwc1 $f1, -0x67DC(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f23
    c.lt.s $f0, $f1
    bc1fl L002DD300
    mov.s $f0, $f1
L002DD300:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002DD314
    mov.s $f12, $f0
L002DD314:
    addiu a0, sp, 0x250
    jal func_0016F6D0
    addiu a1, sp, 0x260
    addiu a0, s3, 0xF0
    jal func_001F92E0
    addiu a1, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xF0
    sw v0, 0x25C(sp)
    addiu a2, sp, 0x3B0
    jal func_000ED2F0
    sw v0, 0x26C(sp)
    jal func_001F93A0
    addiu a0, sp, 0x350
    lwc1 $f1, -0x67D8(gp)
    c.lt.s $f1, $f0
    bc1fl L002DD3C0
    addiu a0, sp, 0x200
    mov.s $f12, $f0
    addiu a0, sp, 0x240
    jal func_0016F6F0
    addiu a1, sp, 0x350
    lwc1 $f12, -0x67D8(gp)
    addiu a0, sp, 0x230
    jal func_0016F6D0
    addiu a1, sp, 0x240
    addiu a0, sp, 0x220
    addiu a1, sp, 0x3B0
    jal func_000ED300
    addiu a2, sp, 0x230
    addiu a0, sp, 0x210
    addiu a1, s3, 0xF0
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x21C(sp)
    sw v0, 0x22C(sp)
    sw v0, 0x23C(sp)
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x200
L002DD3C0:
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, s3, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    sw v0, 0x20C(sp)
    addiu a2, sp, 0x3B0
    jal func_000DB420
    sw v0, 0x35C(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x340
    sw v1, 0x1FC(sp)
    mtc1 v0, $f0
    lwc1 $f1, 0xE4(s3)
    addiu a1, s3, 0xE0
    addiu a2, s3, 0xA0
    add.s $f0, $f1, $f0
    jal func_000ED2F0
    swc1 $f0, 0xE4(s3)
    addiu a0, sp, 0x340
    addiu a1, sp, 0x3CC
    jal func_000D7590
    addiu a2, sp, 0x3C8
    lwc1 $f1, 0x3CC(sp)
    lui v0, 0x3BB4
    lwc1 $f0, 0x3C8(sp)
    addiu a0, sp, 0x340
    mtc1 v0, $f2
    cvt.s.w $f1, $f1
    cvt.s.w $f0, $f0
    mul.s $f22, $f2, $f1
    jal func_001F93A0
    mul.s $f21, $f2, $f0
    lwc1 $f25, 0x6C(s3)
    mov.s $f20, $f0
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f25
    bc1fl L002DD4CC
    lwc1 $f26, 0x60(s3)
    lwc1 $f22, 0x60(s3)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1E0
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1E0
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_002DC5F0
    mov.s $f14, $f20
    addiu a0, sp, 0x1C0
    addiu a1, s3, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    b L002DD580
    sw v0, 0x1EC(sp)
L002DD4CC:
    jal func_000F28E0
    sub.s $f12, $f22, $f26
    mov.s $f24, $f0
    jal func_00688688
    mov.s $f12, $f24
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    c.lt.s $f25, $f0
    bc1fl L002DD584
    lwc1 $f25, 0x70(s3)
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f24
    bc1fl L002DD520
    sub.s $f12, $f26, $f25
    jal func_000F28E0
    add.s $f12, $f26, $f25
    b L002DD52C
    mov.s $f22, $f0
L002DD520:
    jal func_000F28E0
    nop
    mov.s $f22, $f0
L002DD52C:
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1B0
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_002DC5F0
    mov.s $f14, $f20
    addiu a0, sp, 0x190
    addiu a1, s3, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
L002DD580:
    lwc1 $f25, 0x70(s3)
L002DD584:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f25
    bc1fl L002DD5F4
    lwc1 $f26, 0x64(s3)
    lwc1 $f21, 0x64(s3)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x180
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x180
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_002DC5F0
    mov.s $f14, $f20
    addiu a0, sp, 0x160
    addiu a1, s3, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    b L002DD6A8
    sw v0, 0x18C(sp)
L002DD5F4:
    jal func_000F28E0
    sub.s $f12, $f21, $f26
    mov.s $f24, $f0
    jal func_00688688
    mov.s $f12, $f24
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    c.lt.s $f25, $f0
    bc1fl L002DD6AC
    lwc1 $f24, 0x7C(s3)
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f24
    bc1fl L002DD648
    sub.s $f12, $f26, $f25
    jal func_000F28E0
    add.s $f12, $f26, $f25
    b L002DD654
    mov.s $f21, $f0
L002DD648:
    jal func_000F28E0
    nop
    mov.s $f21, $f0
L002DD654:
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_002DC5F0
    mov.s $f14, $f20
    addiu a0, sp, 0x130
    addiu a1, s3, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
L002DD6A8:
    lwc1 $f24, 0x7C(s3)
L002DD6AC:
    c.lt.s $f24, $f20
    bc1fl L002DD710
    lwc1 $f24, 0x78(s3)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0x12C(sp)
    mov.s $f12, $f22
    addiu a0, sp, 0x110
    mov.s $f13, $f21
    addiu a1, sp, 0x120
    jal func_002DC5F0
    mov.s $f14, $f24
    addiu a0, sp, 0x100
    addiu a1, s3, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    b L002DD770
    sw v0, 0x12C(sp)
L002DD710:
    c.lt.s $f20, $f24
    bc1f L002DD770
    nop
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0xFC(sp)
    mov.s $f12, $f22
    addiu a0, sp, 0xE0
    mov.s $f13, $f21
    addiu a1, sp, 0xF0
    jal func_002DC5F0
    mov.s $f14, $f24
    addiu a0, sp, 0xD0
    addiu a1, s3, 0xA0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
L002DD770:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x34C(sp)
    lbu v1, 0x94(s3)
    bnel v1, v0, L002DD81C
    addiu a0, sp, 0xC0
    addiu a0, sp, 0x3A0
    jal func_001F93A0
    sll s0, s0, 2
    addiu v1, gp, -0x67D0
    addiu v0, gp, -0x67C0
    addu v1, v1, s0
    addu v0, v0, s0
    lwc1 $f2, 0x0(v1)
    lwc1 $f1, 0x0(v0)
    mul.s $f20, $f2, $f0
    c.lt.s $f1, $f20
    bc1fl L002DD7C8
    addiu v0, gp, -0x67C8
    mov.s $f20, $f1
    addiu v0, gp, -0x67C8
L002DD7C8:
    addu v0, v0, s0
    lwc1 $f0, 0x0(v0)
    c.lt.s $f20, $f0
    bc1fl L002DD7E4
    lw a0, 0x8C(s3)
    mov.s $f20, $f0
    lw a0, 0x8C(s3)
L002DD7E4:
    jal func_002384D0
    lwc1 $f12, 0x98(s3)
    mul.s $f12, $f20, $f23
    lw a0, 0x8C(s3)
    addiu a1, s3, 0xA0
    jal func_002385B0
    daddu a2, zero, zero
    lw a0, 0x8C(s3)
    jal func_00238480
    addiu a1, s3, 0xB0
    jal func_00238420
    lw a0, 0x8C(s3)
    b L002DD834
    swc1 $f0, 0x98(s3)
L002DD81C:
    addiu a1, s3, 0xB0
    jal func_000DB420
    addiu a2, s3, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L002DD834:
    addiu a0, sp, 0xB0
    addiu a1, s3, 0xC0
    jal func_000DB420
    addiu a2, s3, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    sw v0, 0xBC(sp)
    jal func_000ED2F0
    addiu a2, s3, 0xC0
    lwc1 $f13, 0x338(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x330(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x2F0
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x2F0
    jal func_001F9F90
    mov.s $f12, $f20
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x84(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x2F0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x80(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x2F0
    neg.s $f12, $f20
    jal func_001F9F90
    addiu a0, sp, 0x2F0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x2F0
    jal func_001FA590
    addiu a2, sp, 0x330
    addiu a0, sp, 0x90
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xC0
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x330
    jal func_000ED300
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x70
    addiu a1, s3, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xC0
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x33C(sp)
    jal func_001F9760
    sw v0, 0x2EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xD0
    jal func_001F9760
    sw v0, 0x2DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    jal func_001F9760
    sw v0, 0x2CC(sp)
    lwc1 $f0, -0x757C(gp)
    lui v1, 0x3BB4
    mtc1 v1, $f1
    lw v0, -0x5288(gp)
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x3C4(sp)
    lw a0, 0x6F8(v0)
    beql a0, zero, L002DD9C8
    daddu a0, s3, zero
    jal func_00299DC0
    nop
    beqz v0, L002DD9C4
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x2E0
    addiu a2, sp, 0x2D0
    addiu a3, sp, 0x2C0
    jal func_003BAB40
    addiu t0, sp, 0x3C4
L002DD9C4:
    daddu a0, s3, zero
L002DD9C8:
    jal func_000F6AF0
    nop
    mov.s $f12, $f0
    daddu a0, s1, zero
    addiu a1, sp, 0x2E0
    addiu a2, sp, 0x2D0
    jal func_000F6370
    addiu a3, sp, 0x2C0
    jal func_000F6AF0
    daddu a0, s3, zero
    mov.s $f13, $f0
    daddu a0, s1, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, 0x3C4(sp)
    jal func_000F68B0
    mul.s $f12, $f1, $f0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    sw v1, 0x3AC(sp)
    sw v1, 0x3BC(sp)
    ld ra, 0x60(sp)
    lwc1 $f26, 0x18(sp)
    lq s3, 0x50(sp)
    lwc1 $f25, 0x14(sp)
    lq s2, 0x40(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x3D0
}
#pragma schedule on

