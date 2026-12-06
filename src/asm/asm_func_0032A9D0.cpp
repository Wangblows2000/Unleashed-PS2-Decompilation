/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F9510(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_0032A9D0(void) {
    addiu sp, sp, -0x2F0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_001640A0
    daddu a0, s1, zero
    lw a0, -0x5028(gp)
    mov.s $f20, $f0
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x2B0
    jal func_001FA490
    addiu a1, v0, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x70
    jal func_00517E30
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x2B0
    jal func_001FA620
    addiu a2, sp, 0x240
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x220
    lwc1 $f12, -0x65A4(gp)
    sw v1, 0x24C(sp)
    sw v1, 0x23C(sp)
    addiu a1, sp, 0x230
    sw v0, 0x234(sp)
    addiu a2, sp, 0x2A0
    sw zero, 0x230(sp)
    jal func_001F9510
    sw zero, 0x238(sp)
    addiu a0, sp, 0x210
    addiu a1, sp, 0x2A0
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    sw v0, 0x21C(sp)
    sw v0, 0x22C(sp)
    jal Vec3_Normalize
    sw v0, 0x23C(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x2A0
    jal func_000ED2F0
    addiu a2, s1, 0xA0
    lwc1 $f1, -0x65A0(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L0032AADC
    mov.s $f0, $f1
L0032AADC:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0032AAF0
    mov.s $f12, $f0
L0032AAF0:
    addiu a0, sp, 0x1F0
    jal func_0016F6D0
    addiu a1, sp, 0x200
    addiu a0, s1, 0xA0
    jal func_001F92E0
    addiu a1, sp, 0x1F0
    lui v0, 0x85
    addiu a0, s1, 0xA0
    addiu v0, v0, -0x5D40
    sw v0, 0x1FC(sp)
    jal Vec3_Normalize
    sw v0, 0x20C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x7C
    sw v0, 0x2AC(sp)
    jal func_00517E30
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2B0
    jal func_001FA590
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0x1EC(sp)
    jal func_000ED2F0
    addiu a2, s1, 0xB0
    lwc1 $f1, -0x659C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L0032AB88
    mov.s $f0, $f1
L0032AB88:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0032AB9C
    mov.s $f12, $f0
L0032AB9C:
    addiu a0, sp, 0x1C0
    jal func_0016F6D0
    addiu a1, sp, 0x1D0
    addiu a0, s1, 0xB0
    jal func_001F92E0
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xB0
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x290
    jal func_000ED2F0
    sw v0, 0x1DC(sp)
    jal func_001F93A0
    addiu a0, sp, 0x280
    lwc1 $f1, -0x6598(gp)
    c.lt.s $f1, $f0
    bc1f L0032AC44
    nop
    mov.s $f12, $f0
    addiu a0, sp, 0x1B0
    jal func_0016F6F0
    addiu a1, sp, 0x280
    lwc1 $f12, -0x6598(gp)
    addiu a0, sp, 0x1A0
    jal func_0016F6D0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x290
    jal func_000ED300
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, s1, 0xB0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
L0032AC44:
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x64
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    jal func_00517E30
    sw v0, 0x17C(sp)
    addiu a0, sp, 0x270
    addiu a1, sp, 0x2B0
    jal func_001FA590
    addiu a2, sp, 0x170
    lwc1 $f0, -0x6594(gp)
    lui v0, 0x3F80
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    mul.s $f0, $f0, $f20
    mtc1 v0, $f4
    nop
    c.lt.s $f4, $f0
    bc1f L0032ACA4
    sw v1, 0x17C(sp)
    b L0032ACAC
    lwc1 $f1, 0x94(s1)
L0032ACA4:
    mov.s $f4, $f0
    lwc1 $f1, 0x94(s1)
L0032ACAC:
    lwc1 $f0, 0x274(sp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L0032ACCC
    sub.s $f3, $f0, $f1
    b L0032ACD4
    lwc1 $f1, 0x94(s1)
L0032ACCC:
    mov.s $f2, $f4
    lwc1 $f1, 0x94(s1)
L0032ACD4:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x94(s1)
    lwc1 $f2, 0x274(sp)
    lwc1 $f1, -0x6590(gp)
    lwc1 $f0, 0x94(s1)
    sub.s $f1, $f2, $f1
    c.lt.s $f0, $f1
    bc1fl L0032AD0C
    lwc1 $f2, 0x274(sp)
    swc1 $f1, 0x94(s1)
    lwc1 $f2, 0x274(sp)
L0032AD0C:
    lwc1 $f1, -0x6590(gp)
    lwc1 $f0, 0x94(s1)
    add.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1fl L0032AD2C
    lwc1 $f0, -0x658C(gp)
    swc1 $f1, 0x94(s1)
    lwc1 $f0, -0x658C(gp)
L0032AD2C:
    addiu a0, sp, 0x260
    addiu a1, s1, 0xB0
    addiu a2, sp, 0x270
    jal func_000ED2F0
    swc1 $f0, 0xC0(s1)
    lwc1 $f13, 0x268(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x260(sp)
    lwc1 $f2, -0x7E3C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f22, $f2, $f0
    lwc1 $f0, 0xC0(s1)
    mul.s $f0, $f0, $f20
    c.lt.s $f1, $f0
    bc1f L0032AD7C
    lwc1 $f21, 0xC4(s1)
    b L0032AD80
    nop
L0032AD7C:
    mov.s $f1, $f0
L0032AD80:
    mtc1 zero, $f20
    nop
    c.le.s $f20, $f1
    bc1tl L0032AD94
    mov.s $f20, $f1
L0032AD94:
    jal func_000F28E0
    sub.s $f12, $f22, $f21
    mul.s $f0, $f0, $f20
    jal func_000F28E0
    add.s $f12, $f21, $f0
    mov.s $f20, $f0
    lwc1 $f0, -0x7ED8(gp)
    neg.s $f1, $f22
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x130
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal func_001FA590
    addiu a2, sp, 0x260
    addiu a0, sp, 0x110
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x120
    lwc1 $f0, -0x7ED8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xD0
    sw v0, 0x11C(sp)
    mul.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xD0
    jal func_001FA590
    addiu a2, sp, 0x260
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xB0
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x260
    sw v0, 0xCC(sp)
    jal func_000ED2F0
    swc1 $f20, 0xC4(s1)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x278(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    swc1 $f0, 0x98(s1)
    lwc1 $f0, 0x270(sp)
    swc1 $f0, 0x90(s1)
    sw v0, 0x26C(sp)
    jal func_00164080
    sw v0, 0x27C(sp)
    mov.s $f20, $f0
    jal func_001640A0
    daddu a0, s1, zero
    c.le.s $f20, $f0
    bc1tl L0032AF88
    ld ra, 0x30(sp)
    lui v0, 0x85
    addiu a1, s0, 0x14C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x250
    jal func_00517E30
    sw v0, 0x25C(sp)
    lw a0, 0x5C(s1)
    jal func_00212E30
    addiu a1, s1, 0xA0
    lw a0, 0x5C(s1)
    jal func_00212DD0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x80
    addiu a1, s1, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x250
    lui v0, 0x4270
    addiu a0, sp, 0x70
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x80
    jal func_001640A0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6F0
    addiu a1, sp, 0x70
    lw a0, 0x5C(s1)
    jal func_002119A0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    lw s0, 0x5C(s1)
    jal func_001640A0
    daddu a0, s1, zero
    lwc1 $f1, -0x7F04(gp)
    daddu a0, s0, zero
    jal func_0020F470
    mul.s $f12, $f1, $f0
    lw a1, 0x5C(s1)
    jal func_00212E20
    addiu a0, sp, 0x50
    addiu a1, s1, 0x90
    addiu a0, sp, 0x40
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x25C(sp)
    ld ra, 0x30(sp)
L0032AF88:
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x2F0
}
#pragma schedule on

