/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00175B40(void);
extern "C" void func_00175BB0(void);
extern "C" void func_00178640(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E40(void);
extern "C" void func_001834F0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_00184270(void);
extern "C" void func_001873A0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9C80(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_001755B0(void) {
    addiu sp, sp, -0x190
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00175BB0
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    daddu a0, s2, zero
    jal func_001699C0
    addiu a1, sp, 0x170
    jal func_001F93A0
    addiu a0, sp, 0x170
    mov.s $f20, $f0
    addiu a0, sp, 0x160
    mov.s $f12, $f0
    jal func_0016F6F0
    addiu a1, sp, 0x170
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s1, zero
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x150
    sw v0, 0x15C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x140
    sw v0, 0x14C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    daddu a0, s1, zero
    jal func_00184230
    daddu s0, zero, zero
    lwc1 $f1, -0x7DA4(gp)
    c.lt.s $f0, $f1
    bc1fl L00175690
    sw zero, 0x64(s2)
    jal func_0017F480
    daddu a0, s1, zero
    lwc1 $f1, 0x64(s2)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x64(s2)
L00175690:
    lwc1 $f0, -0x7DA4(gp)
    c.le.s $f20, $f0
    bc1tl L001757F8
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    lbu v0, 0x60(s2)
    beql v0, zero, L001756F0
    addiu a0, sp, 0xE0
    addiu a0, sp, 0x100
    jal func_0016E680
    daddu a1, s1, zero
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    b L00175778
    sw v0, 0x10C(sp)
L001756F0:
    jal func_00184270
    daddu a1, s1, zero
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    jal func_00182E40
    sw v0, 0xEC(sp)
    daddu a1, v0, zero
    jal func_001F9C80
    addiu a0, sp, 0x120
    jal func_0067AFC8
    lwc1 $f12, -0x7D8C(gp)
    mov.s $f20, $f0
    addiu a0, sp, 0x130
    jal func_001F9300
    addiu a1, sp, 0x120
    c.le.s $f0, $f20
    bc1t L0017576C
    nop
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L0017576C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
L00175778:
    lwc1 $f1, 0x64(s2)
    lwc1 $f0, -0x7DE0(gp)
    c.le.s $f1, $f0
    bc1tl L00175794
    lw a0, 0x114(s1)
    b L001757E8
    daddiu s0, zero, 0x1
L00175794:
    addiu a1, sp, 0x18C
    addiu a2, sp, 0x188
    jal func_00167510
    addiu a3, zero, 0xF
    beql v0, zero, L001757BC
    lwc1 $f1, -0x5148(gp)
    jal func_00167660
    lw a0, 0x18C(sp)
    lwc1 $f1, 0x188(sp)
    mul.s $f1, $f1, $f0
L001757BC:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    mov.s $f20, $f0
    addiu a0, sp, 0x130
    jal func_001F9300
    addiu a1, sp, 0x160
    c.le.s $f0, $f20
    bc1t L001757E8
    nop
    daddiu s0, zero, 0x1
L001757E8:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0017581C
    sw v0, 0x13C(sp)
L001757F8:
    jal func_00184230
    nop
    lui v0, 0x4120
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0017581C
    daddu s0, zero, zero
    daddiu s0, zero, 0x1
L0017581C:
    beql s0, zero, L00175838
    addiu a0, sp, 0xB0
    addiu a0, s1, 0x120
    jal func_00178640
    addiu a1, zero, 0x1
    b L00175944
    addiu a0, sp, 0x150
L00175838:
    jal func_00184270
    daddu a1, s1, zero
    addiu a0, sp, 0x110
    jal func_0016FF70
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a1, sp, 0x184
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x180
    sw v0, 0xBC(sp)
    lw a0, 0x114(s1)
    jal func_00167510
    addiu a3, zero, 0xB
    beql v0, zero, L00175884
    lwc1 $f12, -0x5148(gp)
    jal func_00167660
    lw a0, 0x184(sp)
    lwc1 $f1, 0x180(sp)
    mul.s $f12, $f1, $f0
L00175884:
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0x110
    addiu a0, sp, 0x90
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    jal func_001F93A0
    sw v0, 0xAC(sp)
    mov.s $f20, $f0
    jal func_0017F480
    daddu a0, s1, zero
    mul.s $f20, $f20, $f0
    jal func_00184230
    daddu a0, s1, zero
    c.le.s $f20, $f0
    bc1t L00175934
    nop
    addiu a0, sp, 0x80
    jal func_00183720
    daddu a1, s1, zero
    addiu a0, sp, 0x70
    jal func_0016FF70
    addiu a1, sp, 0x80
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6F0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
L00175934:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    addiu a0, sp, 0x150
L00175944:
    jal func_001F92E0
    addiu a1, sp, 0x140
    jal func_0017F480
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x150
    jal func_001834F0
    mov.s $f12, $f0
    jal func_00175B40
    daddu a0, s2, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

