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
extern "C" void func_001FA0B0(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00238420(void);
extern "C" void func_00238480(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238560(void);
extern "C" void func_002385B0(void);
extern "C" void func_00299DC0(void);
extern "C" void func_00303660(void);
extern "C" void func_003BAB40(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00362500(void) {
    addiu sp, sp, -0x3C0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_001640A0
    daddu a0, s3, zero
    lw a0, -0x5028(gp)
    mov.s $f21, $f0
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    lw a0, -0x5028(gp)
    sltu s0, zero, v0
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x3A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3AC(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x280
    addiu a1, sp, 0x3A0
    jal func_000DB420
    addiu a2, v0, 0xD0
    lwc1 $f0, -0x6424(gp)
    lui v0, 0x85
    lwc1 $f1, 0x3A4(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x270
    sw v0, 0x39C(sp)
    lw v0, -0x5028(gp)
    add.s $f0, $f1, $f0
    sw zero, 0x390(sp)
    sw zero, 0x394(sp)
    addiu a1, v0, 0xD0
    addiu a2, v0, 0xE0
    swc1 $f0, 0x3A4(sp)
    jal func_000ED2F0
    sw zero, 0x398(sp)
    addiu a0, sp, 0x260
    addiu a1, sp, 0x270
    jal func_0016F6F0
    mov.s $f12, $f21
    lwc1 $f12, -0x6420(gp)
    addiu a0, sp, 0x380
    jal func_0016F6D0
    addiu a1, sp, 0x260
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    sw v0, 0x26C(sp)
    jal func_001F93A0
    sw v0, 0x27C(sp)
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1f L0036267C
    mov.s $f20, $f0
    lwc1 $f2, -0x641C(gp)
    c.lt.s $f0, $f2
    bc1fl L0036264C
    lwc1 $f1, -0x6418(gp)
    lui v0, 0x3F80
    addiu a0, sp, 0x380
    mtc1 v0, $f1
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    jal func_001F94D0
    mul.s $f12, $f0, $f2
    lwc1 $f1, -0x6418(gp)
L0036264C:
    c.lt.s $f1, $f20
    bc1f L0036267C
    nop
    lui v0, 0x3F80
    addiu a0, sp, 0x380
    mtc1 v0, $f0
    nop
    div.s $f0, $f0, $f20
    nop
    nop
    jal func_001F94D0
    mul.s $f12, $f0, $f1
L0036267C:
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x37C(sp)
    lui v0, 0x85
    sw zero, 0x350(sp)
    addiu v0, v0, 0x998
    sw v0, 0x35C(sp)
    addiu v0, sp, 0x370
    beqz s2, L003626C0
    sw v0, 0x360(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x350
L003626C0:
    lw a2, 0x360(sp)
    addiu a0, sp, 0x250
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x25C(sp)
    mov.s $f20, $f0
    jal func_001F93A0
    addiu a0, sp, 0x370
    c.lt.s $f20, $f0
    bc1fl L00362700
    addiu a2, sp, 0x380
    addiu a2, sp, 0x370
L00362700:
    addiu a0, sp, 0x240
    jal func_000DB420
    addiu a1, sp, 0x390
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, -0x59D0
    sw v0, 0x35C(sp)
    addiu a0, sp, 0x230
    sw v1, 0x24C(sp)
    addiu a1, sp, 0x3A0
    sw v1, 0x37C(sp)
    addiu a2, s3, 0xB0
    jal func_000ED2F0
    sw v1, 0x38C(sp)
    lwc1 $f1, -0x6458(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f21
    c.lt.s $f0, $f1
    bc1fl L0036275C
    mov.s $f0, $f1
L0036275C:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L00362770
    mov.s $f12, $f0
L00362770:
    addiu a0, sp, 0x220
    jal func_0016F6D0
    addiu a1, sp, 0x230
    addiu a0, s3, 0xB0
    jal func_001F92E0
    addiu a1, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xB0
    sw v0, 0x22C(sp)
    addiu a2, sp, 0x3A0
    jal func_000ED2F0
    sw v0, 0x23C(sp)
    jal func_001F93A0
    addiu a0, sp, 0x340
    lwc1 $f1, -0x6454(gp)
    c.lt.s $f1, $f0
    bc1fl L0036281C
    addiu a0, sp, 0x1D0
    mov.s $f12, $f0
    addiu a0, sp, 0x210
    jal func_0016F6F0
    addiu a1, sp, 0x340
    lwc1 $f12, -0x6454(gp)
    addiu a0, sp, 0x200
    jal func_0016F6D0
    addiu a1, sp, 0x210
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x3A0
    jal func_000ED300
    addiu a2, sp, 0x200
    addiu a0, sp, 0x1E0
    addiu a1, s3, 0xB0
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x1D0
L0036281C:
    addiu a1, sp, 0x3A0
    jal func_000DB420
    addiu a2, s3, 0xB0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x1DC(sp)
    sw v1, 0x34C(sp)
    lbu v1, 0x78(s3)
    bne v1, v0, L00362B00
    lwc1 $f20, 0xA0(s3)
    addiu a0, sp, 0x330
    addiu a1, sp, 0x3A0
    jal func_000ED2F0
    addiu a2, s3, 0x80
    lwc1 $f1, 0xA0(s3)
    lwc1 $f0, -0x7ED8(gp)
    neg.s $f1, $f1
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x190
    addiu a0, sp, 0x180
    addiu a1, sp, 0x190
    jal func_001FA590
    addiu a2, sp, 0x330
    addiu a0, sp, 0x170
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    lwc1 $f0, 0x338(sp)
    sw v0, 0x18C(sp)
    lwc1 $f1, 0x68(s3)
    c.lt.s $f0, $f1
    bc1fl L003628C4
    lwc1 $f1, 0x6C(s3)
    swc1 $f1, 0x338(sp)
    lwc1 $f1, 0x6C(s3)
L003628C4:
    lwc1 $f0, 0x338(sp)
    c.lt.s $f1, $f0
    bc1fl L003628DC
    lwc1 $f1, -0x7ED8(gp)
    swc1 $f1, 0x338(sp)
    lwc1 $f1, -0x7ED8(gp)
L003628DC:
    lwc1 $f0, 0xA0(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x130
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal func_001FA590
    addiu a2, sp, 0x330
    addiu a0, sp, 0x110
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3A0
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x330
    jal func_000ED2F0
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xF0
    addiu a1, s3, 0x80
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    lwc1 $f12, 0x7C(s3)
    jal func_002384D0
    lw a0, 0x70(s3)
    addiu a0, sp, 0x390
    jal func_001F93A0
    sll s0, s0, 2
    addiu v1, gp, -0x6448
    addiu v0, gp, -0x6440
    addu v1, v1, s0
    addu v0, v0, s0
    lwc1 $f2, 0x0(v1)
    lwc1 $f1, 0x0(v0)
    mul.s $f2, $f2, $f0
    c.lt.s $f2, $f1
    bc1fl L0036299C
    addiu v0, gp, -0x6438
    mov.s $f2, $f1
    addiu v0, gp, -0x6438
L0036299C:
    addu v0, v0, s0
    lwc1 $f0, 0x0(v0)
    c.lt.s $f0, $f2
    bc1fl L003629B8
    mul.s $f12, $f2, $f21
    mov.s $f2, $f0
    mul.s $f12, $f2, $f21
L003629B8:
    lw a0, 0x70(s3)
    addiu a1, s3, 0x80
    jal func_002385B0
    daddu a2, zero, zero
    jal func_00238420
    lw a0, 0x70(s3)
    swc1 $f0, 0x7C(s3)
    lw a0, 0x70(s3)
    jal func_00238480
    addiu a1, s3, 0x80
    lui v0, 0x85
    addiu a1, s3, 0x90
    addiu v0, v0, -0x5D40
    sw v0, 0x33C(sp)
    lwc1 $f1, 0x7C(s3)
    lw a0, 0x70(s3)
    lwc1 $f0, 0x64(s3)
    jal func_00238560
    add.s $f12, $f1, $f0
    addiu a0, sp, 0x320
    addiu a1, s3, 0x90
    jal func_000ED2F0
    addiu a2, s3, 0x80
    lwc1 $f13, 0x328(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x320(sp)
    lwc1 $f2, -0x7ED0(gp)
    lui v0, 0x3BB4
    mtc1 v0, $f1
    addiu v1, gp, -0x6430
    lui a0, 0x85
    addu v1, v1, s0
    mul.s $f0, $f2, $f0
    lui v0, 0x3F80
    addiu a0, a0, -0x5D40
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xA0(s3)
    lwc1 $f1, 0x0(v1)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f21, $f1
    c.lt.s $f0, $f1
    bc1f L00362A78
    sw a0, 0x32C(sp)
    b L00362A7C
    nop
L00362A78:
    mov.s $f0, $f1
L00362A7C:
    mtc1 zero, $f21
    nop
    c.le.s $f21, $f0
    bc1tl L00362A90
    mov.s $f21, $f0
L00362A90:
    lwc1 $f0, 0xA0(s3)
    jal func_000F28E0
    sub.s $f12, $f0, $f20
    mtc1 zero, $f1
    nop
    adda.s $f1, $f20
    madd.s $f20, $f0, $f21
    lwc1 $f0, 0xA0(s3)
    jal func_000F28E0
    sub.s $f12, $f20, $f0
    lwc1 $f1, -0x6428(gp)
    c.lt.s $f1, $f0
    bc1f L00362AD8
    mov.s $f21, $f0
    lwc1 $f0, 0xA0(s3)
    jal func_000F28E0
    add.s $f12, $f0, $f1
    mov.s $f20, $f0
L00362AD8:
    lwc1 $f1, -0x6428(gp)
    neg.s $f0, $f1
    c.lt.s $f21, $f0
    bc1fl L00362B00
    swc1 $f20, 0xA0(s3)
    lwc1 $f0, 0xA0(s3)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    mov.s $f20, $f0
    swc1 $f20, 0xA0(s3)
L00362B00:
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x80
    jal func_001F9760
    sw v0, 0x31C(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x3A0
    jal func_000ED2F0
    addiu a2, sp, 0x310
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x3BC
    jal func_000D7590
    addiu a2, sp, 0x3B8
    lwc1 $f2, 0x3BC(sp)
    lui v0, 0x3BB4
    lwc1 $f1, 0x3B8(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    cvt.s.w $f2, $f2
    sw v1, 0xEC(sp)
    mtc1 v0, $f3
    cvt.s.w $f1, $f1
    lwc1 $f0, 0x60(s3)
    mul.s $f2, $f3, $f2
    mul.s $f20, $f3, $f1
    sub.s $f12, $f2, $f0
    jal func_000F28E0
    swc1 $f0, 0xA4(s3)
    lwc1 $f2, -0x6450(gp)
    c.lt.s $f2, $f0
    bc1fl L00362B9C
    neg.s $f1, $f2
    sub.s $f0, $f0, $f2
    lwc1 $f1, 0x60(s3)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    b L00362BBC
    swc1 $f0, 0xA4(s3)
L00362B9C:
    c.lt.s $f0, $f1
    bc1fl L00362BC0
    lwc1 $f0, 0xA0(s3)
    add.s $f0, $f0, $f2
    lwc1 $f1, 0x60(s3)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    swc1 $f0, 0xA4(s3)
L00362BBC:
    lwc1 $f0, 0xA0(s3)
L00362BC0:
    sub.s $f12, $f20, $f0
    jal func_000F28E0
    swc1 $f0, 0xA8(s3)
    lwc1 $f2, -0x644C(gp)
    c.lt.s $f2, $f0
    bc1fl L00362BF4
    neg.s $f1, $f2
    sub.s $f0, $f0, $f2
    lwc1 $f1, 0xA0(s3)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    b L00362C14
    swc1 $f0, 0xA8(s3)
L00362BF4:
    c.lt.s $f0, $f1
    bc1f L00362C14
    nop
    add.s $f0, $f0, $f2
    lwc1 $f1, 0xA0(s3)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    swc1 $f0, 0xA8(s3)
L00362C14:
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2C0
    sw v0, 0x30C(sp)
    addiu a1, a1, 0x2DE0
    lui v0, 0x3F80
    sw zero, 0x300(sp)
    sw v0, 0x308(sp)
    jal func_001FA490
    sw zero, 0x304(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x310
    jal func_00517E30
    sw v0, 0xDC(sp)
    addiu a0, sp, 0x2C0
    jal func_001FA0B0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0xA8(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x2C0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0xA4(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x2C0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x310
    jal func_000ED2F0
    addiu a2, sp, 0x3A0
    jal func_001F93A0
    addiu a0, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2C0
    swc1 $f0, 0xB8(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xBC(sp)
    addiu a2, sp, 0xB0
    sw zero, 0xB0(sp)
    jal func_001FA590
    sw zero, 0xB4(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x310
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    jal func_001F9760
    sw v0, 0x2BC(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x2A4(sp)
    sw v1, 0x2AC(sp)
    addiu a0, sp, 0x290
    sw v1, 0x29C(sp)
    addiu a1, sp, 0x300
    sw zero, 0x2A0(sp)
    jal func_001F9760
    sw zero, 0x2A8(sp)
    lwc1 $f0, -0x757C(gp)
    lui v1, 0x3BB4
    mtc1 v1, $f1
    lw v0, -0x5288(gp)
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x3B4(sp)
    lw a0, 0x6F8(v0)
    beql a0, zero, L00362DA0
    daddu a0, s3, zero
    jal func_00299DC0
    nop
    beqz v0, L00362D9C
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x2B0
    addiu a2, sp, 0x2A0
    addiu a3, sp, 0x290
    jal func_003BAB40
    addiu t0, sp, 0x3B4
L00362D9C:
    daddu a0, s3, zero
L00362DA0:
    jal func_000F6AF0
    nop
    mov.s $f12, $f0
    daddu a0, s1, zero
    addiu a1, sp, 0x2B0
    addiu a2, sp, 0x2A0
    jal func_000F6370
    addiu a3, sp, 0x290
    jal func_000F6AF0
    daddu a0, s3, zero
    mov.s $f13, $f0
    daddu a0, s1, zero
    lwc1 $f0, 0x3B4(sp)
    lwc1 $f1, -0x7E84(gp)
    jal func_000F68B0
    mul.s $f12, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x310
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    jal func_001F9760
    sw v0, 0x8C(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x74(sp)
    sw v1, 0x7C(sp)
    addiu a0, sp, 0x60
    sw v1, 0x6C(sp)
    addiu a1, sp, 0x300
    sw zero, 0x70(sp)
    jal func_001F9760
    sw zero, 0x78(sp)
    jal func_000F6AF0
    daddu a0, s3, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x80
    mov.s $f12, $f0
    addiu a2, sp, 0x70
    jal func_00303660
    addiu a3, sp, 0x60
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    sw v1, 0x30C(sp)
    sw v1, 0x31C(sp)
    sw v1, 0x39C(sp)
    sw v1, 0x3AC(sp)
    ld ra, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x3C0
}
#pragma schedule on

