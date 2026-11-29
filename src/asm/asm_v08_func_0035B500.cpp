/* ASM FALLBACK: two C attempts (vector temporaries, clamp register choice, const-float global) did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F68B0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00299DC0(void);
extern "C" void func_00303660(void);
extern "C" void func_003BAB40(void);
#pragma schedule off
extern "C" asm void func_0035B500(void) {
    addiu sp, sp, -0x300
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_001640A0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_001F94C0
    sw v0, 0x2EC(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x2E0
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2E0
    sw v0, 0x1EC(sp)
    jal func_000ED2F0
    addiu a2, s1, 0xD0
    lwc1 $f1, -0x648C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L0035B590
    mov.s $f0, $f1
L0035B590:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0035B5A4
    mov.s $f12, $f0
L0035B5A4:
    addiu a0, sp, 0x1C0
    jal func_0016F6D0
    addiu a1, sp, 0x1D0
    addiu a0, s1, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xD0
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x2E0
    jal func_000ED2F0
    sw v0, 0x1DC(sp)
    jal func_001F93A0
    addiu a0, sp, 0x2D0
    lwc1 $f1, -0x6488(gp)
    c.lt.s $f1, $f0
    bc1fl L0035B650
    addiu a0, sp, 0x170
    mov.s $f12, $f0
    addiu a0, sp, 0x1B0
    jal func_0016F6F0
    addiu a1, sp, 0x2D0
    lwc1 $f12, -0x6488(gp)
    addiu a0, sp, 0x1A0
    jal func_0016F6D0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x2E0
    jal func_000ED300
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, s1, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x170
L0035B650:
    addiu a1, sp, 0x2E0
    jal func_000DB420
    addiu a2, s1, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x90
    sw v0, 0x17C(sp)
    sw v0, 0x2DC(sp)
    jal func_001F9760
    sw v0, 0x2CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2E0
    jal func_001F9760
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xB0
    jal func_001F9760
    sw v0, 0x2AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xC0
    jal func_001F9760
    sw v0, 0x29C(sp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2A0
    jal func_001F93A0
    addiu a0, sp, 0x160
    mtc1 zero, $f1
    nop
    c.eq.s $f1, $f0
    bc1t L0035B6F4
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0035B6F4:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L0035B728
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, s1, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0035B85C
    sw v0, 0x15C(sp)
L0035B728:
    addiu a0, sp, 0x140
    addiu a1, sp, 0x2B0
    jal func_000ED2F0
    addiu a2, sp, 0x2A0
    addiu a0, sp, 0x130
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2A0
    addiu a0, sp, 0x120
    jal func_001F93C0
    addiu a1, sp, 0x130
    addiu a0, sp, 0x110
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2A0
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0x120
    mov.s $f20, $f0
    jal func_001F93A0
    addiu a0, sp, 0x110
    nop
    nop
    div.s $f20, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1f L0035B7D0
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x100
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, s1, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0035B85C
    sw v0, 0x10C(sp)
L0035B7D0:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1fl L0035B808
    sub.s $f12, $f0, $f20
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, s1, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0035B85C
    sw v0, 0xFC(sp)
L0035B808:
    addiu a0, sp, 0xE0
    jal func_0016F6D0
    addiu a1, s1, 0x90
    mov.s $f12, $f20
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, s1, 0xA0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    jal func_000ED300
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
L0035B85C:
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lw v0, 0x5C(s1)
    bnel v0, zero, L0035B8C0
    lui a1, 0x7C
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    lwc1 $f1, 0x284(sp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    b L0035B978
    swc1 $f0, 0x284(sp)
L0035B8C0:
    addiu a0, sp, 0x240
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x84(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x240
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x80(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x240
    addiu a0, sp, 0x2C0
    jal func_001F94F0
    addiu a1, sp, 0x2E0
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    swc1 $f0, 0x98(sp)
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x90
    sw zero, 0x90(sp)
    jal func_001FA590
    sw zero, 0x94(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2C0
    sw v0, 0x9C(sp)
    jal func_000ED300
    addiu a2, sp, 0x230
    addiu a0, sp, 0x70
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x23C(sp)
L0035B978:
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x224(sp)
    sw v1, 0x22C(sp)
    addiu a0, sp, 0x210
    sw v1, 0x21C(sp)
    addiu a1, sp, 0x2C0
    sw zero, 0x220(sp)
    jal func_001F9760
    sw zero, 0x228(sp)
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    jal func_001F9760
    sw v0, 0x20C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x280
    jal func_001F9760
    sw v0, 0x1FC(sp)
    lwc1 $f0, -0x757C(gp)
    lui v1, 0x3BB4
    mtc1 v1, $f1
    lw v0, -0x5288(gp)
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x2FC(sp)
    lw a0, 0x6F8(v0)
    beql a0, zero, L0035BA28
    daddu a0, s1, zero
    jal func_00299DC0
    nop
    beqz v0, L0035BA24
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x210
    addiu a2, sp, 0x200
    addiu a3, sp, 0x1F0
    jal func_003BAB40
    addiu t0, sp, 0x2FC
L0035BA24:
    daddu a0, s1, zero
L0035BA28:
    jal func_000F6AF0
    nop
    mov.s $f12, $f0
    daddu a0, s0, zero
    addiu a1, sp, 0x210
    addiu a2, sp, 0x200
    jal func_000F6370
    addiu a3, sp, 0x1F0
    jal func_000F6AF0
    daddu a0, s1, zero
    mov.s $f13, $f0
    daddu a0, s0, zero
    lwc1 $f0, 0x2FC(sp)
    lwc1 $f1, -0x7E84(gp)
    jal func_000F68B0
    mul.s $f12, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2C0
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
    jal func_001F9760
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    jal func_001F9760
    sw v0, 0x5C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x280
    jal func_001F9760
    sw v0, 0x4C(sp)
    jal func_000F6AF0
    daddu a0, s1, zero
    daddu a0, s0, zero
    addiu a1, sp, 0x60
    mov.s $f12, $f0
    addiu a2, sp, 0x50
    jal func_00303660
    addiu a3, sp, 0x40
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x22C(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x2CC(sp)
    sw v1, 0x2EC(sp)
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on

