/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F6AF0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9A20(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA590(void);
extern "C" void func_002B0980(void);
extern "C" void Message_MsgGet2DPathPNT_MakeSharedPtr(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4A0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void CPlayer2DNormalCameraNew_vfunc05(void) {
    addiu sp, sp, -0x440
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    daddu s0, a0, zero
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    jal func_001640A0
    daddu a0, s0, zero
    lw a0, -0x5028(gp)
    mov.s $f20, $f0
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s3, v0, zero
    lw s1, 0x344(s2)
    lui v0, 0x85
    addiu a0, sp, 0x410
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x41C(sp)
    lui v0, 0x85
    sw zero, 0x3F0(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x3FC(sp)
    addiu v0, sp, 0x410
    beqz s3, L002B1608
    sw v0, 0x400(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x3F0
L002B1608:
    lw a2, 0x400(sp)
    addiu a0, sp, 0x250
    jal func_000DB420
    addiu a1, sp, 0x410
    lui v0, 0x85
    addiu a0, sp, 0x3E0
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
    jal func_001F94C0
    sw v0, 0x3EC(sp)
    lui v0, 0x85
    sw zero, 0x3C0(sp)
    addiu v0, v0, 0x998
    sw v0, 0x3CC(sp)
    addiu v0, sp, 0x3E0
    beqz s3, L002B1660
    sw v0, 0x3D0(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x3C0
L002B1660:
    lw a2, 0x3D0(sp)
    addiu a0, sp, 0x240
    jal func_000DB420
    addiu a1, sp, 0x3E0
    lui v0, 0x85
    addiu a0, sp, 0x3B0
    addiu v0, v0, -0x5D40
    sw v0, 0x24C(sp)
    jal func_001F94C0
    sw v0, 0x3BC(sp)
    lui v0, 0x85
    sw zero, 0x390(sp)
    addiu v0, v0, 0x2908
    sw v0, 0x39C(sp)
    addiu v0, sp, 0x3B0
    beqz s3, L002B16B8
    sw v0, 0x3A0(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xC4(t9)
    jalr ra, t9
    addiu a1, sp, 0x390
L002B16B8:
    lw a2, 0x3A0(sp)
    addiu a0, sp, 0x230
    jal func_000DB420
    addiu a1, sp, 0x3B0
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    jal func_001F94C0
    sw v0, 0x38C(sp)
    lui v0, 0x85
    sw zero, 0x360(sp)
    addiu v0, v0, 0x28F8
    sw v0, 0x36C(sp)
    addiu v0, sp, 0x380
    beqz s3, L002B1710
    sw v0, 0x370(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a1, sp, 0x360
L002B1710:
    lw a2, 0x370(sp)
    addiu a0, sp, 0x220
    jal func_000DB420
    addiu a1, sp, 0x380
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x1D80
    sw v1, 0x22C(sp)
    addiu a0, sp, 0x340
    sw v0, 0x33C(sp)
    sw v1, 0x34C(sp)
    jal func_001F94C0
    sw zero, 0x330(sp)
    beqz s3, L002B1760
    addiu a1, sp, 0x330
    lw t9, 0x1C(s3)
    lw t9, 0xD0(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002B1760:
    lbu v0, 0x60(s0)
    mtc1 zero, $f21
    beql v0, zero, L002B19A0
    addiu a0, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x320
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x31C(sp)
    addiu a0, sp, 0x430
    addiu a1, sp, 0x43C
    addiu a2, s0, 0xC0
    addiu a3, sp, 0x320
    jal Message_MsgGet2DPathPNT_MakeSharedPtr
    addiu t0, sp, 0x310
    lw v1, 0x430(sp)
    lw v0, 0x434(sp)
    sw v1, 0x428(sp)
    beqz v0, L002B17D4
    sw v0, 0x42C(sp)
    lw v1, 0x42C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002B17D4:
    lui a1, 0x7D
    daddu a3, s1, zero
    addiu a0, s2, 0x20
    addiu a1, a1, -0x24C0
    addiu a2, zero, 0x159
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x428
    lw s1, 0x42C(sp)
    beql s1, zero, L002B1840
    lw s1, 0x434(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002B183C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002B183C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002B183C:
    lw s1, 0x434(sp)
L002B1840:
    beql s1, zero, L002B188C
    lwc1 $f0, 0x43C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002B1888
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002B1888
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002B1888:
    lwc1 $f0, 0x43C(sp)
L002B188C:
    addiu a0, sp, 0x320
    addiu a1, s0, 0xD0
    jal func_001F9300
    swc1 $f0, 0x64(s0)
    mov.s $f22, $f0
    addiu a0, sp, 0x310
    jal func_001F9300
    addiu a1, s0, 0xE0
    mul.s $f1, $f22, $f0
    lui v0, 0xBE80
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L002B18F8
    addiu a0, sp, 0x1F0
    addiu a0, sp, 0x210
    jal func_0016FF70
    addiu a1, sp, 0x310
    addiu a0, sp, 0x200
    addiu a1, s0, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x210
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    b L002B1910
    sw v0, 0x21C(sp)
L002B18F8:
    addiu a1, s0, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1FC(sp)
L002B1910:
    addiu a0, sp, 0x1E0
    addiu a1, s0, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x320
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    mtc1 zero, $f0
    lwc1 $f1, 0x8C(s0)
    c.eq.s $f0, $f1
    bc1t L002B198C
    nop
    jal func_0067B4A0
    lwc1 $f12, 0xE0(s0)
    lwc1 $f1, -0x7ED0(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x1A0
    addiu a0, sp, 0x300
    addiu a1, sp, 0x1A0
    jal func_001FA590
    addiu a2, s0, 0xD0
    jal func_0067B4A0
    lwc1 $f12, 0x300(sp)
    lwc1 $f1, -0x7E3C(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x30C(sp)
    mul.s $f21, $f1, $f0
L002B198C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x31C(sp)
    b L002B19B8
    sw v0, 0x32C(sp)
L002B19A0:
    addiu a1, sp, 0x380
    jal func_000DB420
    addiu a2, s0, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
L002B19B8:
    addiu a0, sp, 0x2F0
    addiu a1, s0, 0xE0
    jal func_001F9310
    addiu a2, s0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3E0
    sw v0, 0x2EC(sp)
    addiu a2, s0, 0x100
    lui v0, 0x3F80
    sw zero, 0x2E0(sp)
    sw v0, 0x2E4(sp)
    jal func_000ED2F0
    sw zero, 0x2E8(sp)
    lui v1, 0x4000
    lui v0, 0x3F80
    mtc1 v1, $f0
    nop
    div.s $f20, $f20, $f0
    lwc1 $f1, -0x6AB0(gp)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L002B1A24
    mov.s $f0, $f1
L002B1A24:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B1A38
    mov.s $f12, $f0
L002B1A38:
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, sp, 0x180
    addiu a0, s0, 0x100
    jal func_001F92E0
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3E0
    sw v0, 0x17C(sp)
    addiu a2, s0, 0x100
    jal func_000DB420
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x410
    sw v0, 0x16C(sp)
    jal func_000ED2F0
    addiu a2, s0, 0x110
    lwc1 $f1, -0x6AAC(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L002B1AAC
    mov.s $f0, $f1
L002B1AAC:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B1AC0
    mov.s $f12, $f0
L002B1AC0:
    addiu a0, sp, 0x140
    jal func_0016F6D0
    addiu a1, sp, 0x150
    addiu a0, s0, 0x110
    jal func_001F92E0
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x410
    sw v0, 0x14C(sp)
    addiu a2, s0, 0x110
    jal func_000DB420
    sw v0, 0x15C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    jal func_001F94C0
    sw v0, 0x2DC(sp)
    lbu v0, 0x61(s0)
    beql v0, zero, L002B1B3C
    addiu a0, sp, 0x110
    addiu a0, sp, 0x120
    addiu a1, sp, 0x2D0
    jal func_000DB420
    addiu a2, sp, 0x410
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L002B1B54
    sw v0, 0x12C(sp)
L002B1B3C:
    addiu a1, sp, 0x2D0
    jal func_000DB420
    addiu a2, s0, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
L002B1B54:
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x14C
    jal func_00517E30
    sw v0, 0x2CC(sp)
    addiu a0, sp, 0x3E0
    jal func_001F9300
    addiu a1, sp, 0x380
    mov.s $f12, $f0
    addiu a0, sp, 0x100
    jal func_0016F6E0
    addiu a1, sp, 0x380
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x3E0
    jal func_000ED2F0
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F93B0
    sw v0, 0x10C(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002B1BF4
    addiu a0, sp, 0x3B0
    addiu a0, sp, 0xF0
    jal func_001F93C0
    addiu a1, sp, 0x2B0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x3B0
L002B1BF4:
    jal func_001F9300
    addiu a1, s0, 0xE0
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002B1C30
    addiu a0, sp, 0xC0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, s0, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L002B1C58
    sw v0, 0xDC(sp)
L002B1C30:
    jal func_0016FF70
    addiu a1, s0, 0xE0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
L002B1C58:
    lbu v0, 0x61(s0)
    beql v0, zero, L002B1D40
    lbu v0, 0x61(s0)
    addiu a0, sp, 0x3E0
    jal func_001F9300
    addiu a1, sp, 0x3B0
    mtc1 zero, $f4
    nop
    c.le.s $f4, $f0
    bc1tl L002B1C84
    mov.s $f4, $f0
L002B1C84:
    lwc1 $f2, 0x84(s0)
    lwc1 $f3, 0x88(s0)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    lwc1 $f0, -0x6AA8(gp)
    madd.s $f12, $f4, $f3
    c.lt.s $f12, $f0
    bc1fl L002B1CAC
    mov.s $f12, $f0
L002B1CAC:
    addiu a0, sp, 0x2A0
    jal func_0016F6D0
    addiu a1, sp, 0x3B0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x2A0
    jal func_000ED2F0
    addiu a2, s0, 0xA0
    lwc1 $f1, -0x6AA4(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L002B1CE8
    mov.s $f0, $f1
L002B1CE8:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B1CFC
    mov.s $f12, $f0
L002B1CFC:
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, s0, 0xA0
    jal func_001F92E0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0xA0
    sw v0, 0x9C(sp)
    jal func_001F92E0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
    lbu v0, 0x61(s0)
L002B1D40:
    beql v0, zero, L002B1E44
    addiu a0, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2D0
    jal func_001F9760
    sw v0, 0x29C(sp)
    lwc1 $f0, 0x350(sp)
    lwc1 $f3, -0x6AA0(gp)
    c.lt.s $f3, $f0
    bc1fl L002B1D74
    mov.s $f3, $f0
L002B1D74:
    lwc1 $f1, 0x294(sp)
    lui v0, 0x3F80
    lwc1 $f2, -0x6A9C(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f0, $f2, $f3
    swc1 $f0, 0x294(sp)
    lwc1 $f0, -0x6A98(gp)
    mtc1 v0, $f4
    mul.s $f0, $f0, $f20
    c.lt.s $f4, $f0
    bc1fl L002B1DAC
    mov.s $f4, $f0
L002B1DAC:
    lwc1 $f1, 0xB0(s0)
    lwc1 $f0, 0x294(sp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L002B1DD0
    sub.s $f3, $f0, $f1
    b L002B1DD8
    lwc1 $f1, 0xB0(s0)
L002B1DD0:
    mov.s $f2, $f4
    lwc1 $f1, 0xB0(s0)
L002B1DD8:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0xB0(s0)
    lwc1 $f3, 0x414(sp)
    lwc1 $f2, 0xB0(s0)
    lwc1 $f1, -0x6A90(gp)
    sub.s $f0, $f2, $f3
    c.le.s $f0, $f1
    bc1tl L002B1E14
    sub.s $f0, $f3, $f2
    add.s $f0, $f3, $f1
    b L002B1E2C
    swc1 $f0, 0xB0(s0)
L002B1E14:
    lwc1 $f1, -0x6A94(gp)
    c.le.s $f0, $f1
    bc1tl L002B1E30
    lwc1 $f0, 0xB0(s0)
    sub.s $f0, $f3, $f1
    swc1 $f0, 0xB0(s0)
L002B1E2C:
    lwc1 $f0, 0xB0(s0)
L002B1E30:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f0, 0x2D4(sp)
    sw v0, 0x29C(sp)
    addiu a0, sp, 0x80
L002B1E44:
    addiu a1, sp, 0x380
    jal func_000ED2F0
    addiu a2, s0, 0xF0
    lwc1 $f1, -0x6A8C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L002B1E70
    mov.s $f0, $f1
L002B1E70:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B1E84
    mov.s $f12, $f0
L002B1E84:
    addiu a0, sp, 0x70
    jal func_0016F6D0
    addiu a1, sp, 0x80
    addiu a0, s0, 0xF0
    jal func_001F92E0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu a0, s0, 0xF0
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    jal Vec3_Normalize
    sw v0, 0x8C(sp)
    lwc1 $f12, 0x80(s0)
    addiu a0, sp, 0x60
    jal func_0016F6D0
    addiu a1, s0, 0xF0
    addiu a0, sp, 0x2D0
    jal func_001F92E0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    mtc1 zero, $f0
    lwc1 $f1, 0x8C(s0)
    c.eq.s $f0, $f1
    bc1t L002B1F00
    lwc1 $f22, 0x78(s0)
    adda.s $f0, $f22
    jal func_000F28E0
    madd.s $f12, $f21, $f1
    mov.s $f22, $f0
L002B1F00:
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lwc1 $f0, 0x70(s0)
    addiu a0, sp, 0x2E0
    lwc1 $f2, -0x7E84(gp)
    addiu a1, sp, 0x380
    swc1 $f0, 0x280(sp)
    lwc1 $f1, 0x74(s0)
    mul.s $f0, $f2, $f22
    mul.s $f1, $f2, $f1
    swc1 $f0, 0x288(sp)
    jal func_001F9300
    swc1 $f1, 0x284(sp)
    lwc1 $f1, 0x288(sp)
    lwc1 $f12, 0x2F0(sp)
    lwc1 $f13, 0x2F8(sp)
    mul.s $f0, $f1, $f0
    jal func_0067B4B8
    swc1 $f0, 0x288(sp)
    lwc1 $f1, 0x284(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x284(sp)
    lwc1 $f12, 0x94(s0)
    jal func_001F9A20
    addiu a0, sp, 0x284
    lwc1 $f12, 0x98(s0)
    jal func_001F9A20
    addiu a0, sp, 0x288
    lwc1 $f0, 0x280(sp)
    lui v0, 0x3F80
    mtc1 v0, $f4
    swc1 $f0, 0x90(s0)
    lwc1 $f0, -0x6A88(gp)
    mul.s $f0, $f0, $f20
    c.lt.s $f4, $f0
    bc1fl L002B1FA0
    mov.s $f4, $f0
L002B1FA0:
    lwc1 $f1, 0x94(s0)
    lwc1 $f0, 0x284(sp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L002B1FC4
    sub.s $f3, $f0, $f1
    b L002B1FCC
    lwc1 $f1, 0x94(s0)
L002B1FC4:
    mov.s $f2, $f4
    lwc1 $f1, 0x94(s0)
L002B1FCC:
    lui v0, 0x3F80
    mtc1 zero, $f0
    mtc1 v0, $f4
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x94(s0)
    lwc1 $f0, -0x6A84(gp)
    mul.s $f0, $f0, $f20
    c.lt.s $f4, $f0
    bc1fl L002B1FF8
    mov.s $f4, $f0
L002B1FF8:
    lwc1 $f1, 0x98(s0)
    lwc1 $f0, 0x288(sp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L002B201C
    sub.s $f3, $f0, $f1
    b L002B2024
    lwc1 $f1, 0x98(s0)
L002B201C:
    mov.s $f2, $f4
    lwc1 $f1, 0x98(s0)
L002B2024:
    addiu a0, sp, 0x270
    mtc1 zero, $f0
    addiu a1, s0, 0x90
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    jal func_002B0980
    swc1 $f0, 0x98(s0)
    addiu a0, sp, 0x260
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x2D0
    jal func_000F6AF0
    daddu a0, s0, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x260
    mov.s $f12, $f0
    addiu a2, sp, 0x2E0
    jal func_000F6370
    addiu a3, sp, 0x2D0
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw a0, 0x26C(sp)
    sw a0, 0x27C(sp)
    sw a0, 0x28C(sp)
    sw a0, 0x2BC(sp)
    sw a0, 0x2CC(sp)
    sw a0, 0x2DC(sp)
    sw a0, 0x2EC(sp)
    sw a0, 0x2FC(sp)
    sw a0, 0x34C(sp)
    sw v1, 0x33C(sp)
    sw v1, 0x36C(sp)
    sw a0, 0x38C(sp)
    sw v1, 0x39C(sp)
    sw a0, 0x3BC(sp)
    sw v1, 0x3CC(sp)
    sw v1, 0x3FC(sp)
    sw a0, 0x3EC(sp)
    sw a0, 0x41C(sp)
    ld ra, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x440
}
#pragma schedule on
/* CPlayer2DNormalCameraNew_vfunc05 was func_002B1570 (address 0x002B1570); evidence: analysis/naming/names.csv */
