/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_001090D0(void);
extern "C" void func_00109970(void);
extern "C" void func_001099E0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001F7E60(void);
extern "C" void func_001F81F0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9840(void);
extern "C" void func_001F9A70(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00211A00(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_002152F0(void);
extern "C" void GimRing_Construct(void);
extern "C" void func_0041DC30(void);
extern "C" void GimRingGet_Construct(void);
#pragma schedule off
extern "C" asm void func_0041EAE0(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x40(sp)
    mtc1 zero, $f0
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    lwc1 $f1, 0x1C0(a0)
    mov.s $f20, $f12
    sub.s $f1, $f1, $f20
    c.le.s $f1, $f0
    bc1f L0041EB2C
    swc1 $f1, 0x1C0(a0)
    lhu v1, 0x4(s0)
    ori v1, v1, 0x1
    b L0041EEC8
    sh v1, 0x4(s0)
L0041EB2C:
    jal func_001F7E60
    addiu a0, sp, 0x1B0
    addiu a0, sp, 0x1A0
    jal func_001F9D00
    addiu a1, s0, 0xC0
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1B0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, s0, 0x1B0
    jal func_001F92E0
    addiu a1, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    jal func_001F93C0
    sw v0, 0x12C(sp)
    addiu a0, s0, 0x1B0
    jal func_001F9300
    addiu a1, sp, 0x190
    mov.s $f12, $f0
    addiu a0, sp, 0x180
    jal func_0016F6D0
    addiu a1, sp, 0x190
    addiu a0, sp, 0x170
    addiu a1, s0, 0x1B0
    jal func_000ED2F0
    addiu a2, sp, 0x180
    lui v0, 0x4140
    lui a1, 0x7C
    addiu a0, sp, 0x170
    addiu a1, a1, 0x2DD0
    mtc1 v0, $f12
    jal func_001F9840
    mov.s $f13, $f20
    addiu a0, sp, 0x110
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0x180
    addiu a0, sp, 0x100
    addiu a1, s0, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    daddu a1, zero, zero
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    jal func_00109970
    sw v0, 0x19C(sp)
    daddu a0, v0, zero
    jal func_002119A0
    addiu a1, s0, 0x1B0
    daddu a0, s0, zero
    jal func_00109970
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_00212DD0
    addiu a1, sp, 0x1A0
    daddu a0, s0, zero
    jal func_00109970
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_0020F470
    mov.s $f12, $f20
    daddu a0, s0, zero
    jal func_00109970
    daddu a1, zero, zero
    daddu a1, v0, zero
    jal func_00212E20
    addiu a0, sp, 0xF0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xC0
    sw v1, 0xEC(sp)
    addiu a1, sp, 0xD0
    sw v1, 0xFC(sp)
    sw v1, 0x14C(sp)
    sw v0, 0x144(sp)
    sw v0, 0xD4(sp)
    sw v1, 0x15C(sp)
    sw v1, 0xDC(sp)
    sb zero, 0x130(sp)
    sw zero, 0x140(sp)
    sw zero, 0x148(sp)
    sw zero, 0x150(sp)
    sw zero, 0x154(sp)
    sw zero, 0x158(sp)
    sw zero, 0xD0(sp)
    jal func_0016FF70
    sw zero, 0xD8(sp)
    daddu a0, s0, zero
    jal func_00109970
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x130
    mov.s $f12, $f20
    addiu a2, sp, 0xC0
    jal func_00211A00
    addiu a3, zero, 0x1
    lbu v0, 0x130(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    beqz v0, L0041ED3C
    sw v1, 0xDC(sp)
    addiu a0, s0, 0x1B0
    addiu a2, sp, 0x140
    jal func_001F9A70
    daddu a1, a0, zero
    lwc1 $f12, -0x7EFC(gp)
    jal func_001F94D0
    addiu a0, s0, 0x1B0
    addiu a0, sp, 0xB0
    addiu a1, s0, 0x1B0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x1A0
    jal func_001F92E0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
L0041ED3C:
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x15C(sp)
    jal func_001FA410
    sw v0, 0x14C(sp)
    addiu a0, s0, 0xC0
    jal func_001FA490
    addiu a1, sp, 0x70
    daddu a0, s0, zero
    jal func_001090D0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_002152F0
    addiu a1, s0, 0xC0
    lwc1 $f1, 0x1C4(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f20
    c.le.s $f1, $f0
    bc1f L0041EEB8
    swc1 $f1, 0x1C4(s0)
    swc1 $f0, 0x1C4(s0)
    daddu a0, s0, zero
    jal func_001099E0
    addiu a1, zero, 0x1
    beql v0, zero, L0041EE1C
    addiu a0, sp, 0x60
    jal func_000D6BD0
    addiu a0, zero, 0x1C0
    beqz v0, L0041EDFC
    daddu s1, v0, zero
    lwc1 $f20, 0x1A8(s0)
    daddu a0, s1, zero
    lwc1 $f21, 0x1A4(s0)
    jal GimRing_Construct
    addiu a1, s0, 0x174
    lui v1, 0x86
    lui a0, 0x86
    addiu v1, v1, -0x7710
    addiu a0, a0, -0x76E0
    sw v1, 0x1C(s1)
    addiu v1, zero, 0x1
    sw a0, 0x48(s1)
    sw v1, 0x1B0(s1)
    swc1 $f21, 0x1A4(s1)
    swc1 $f20, 0x1A8(s1)
L0041EDFC:
    lhu a0, 0x4(s0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    ori a0, a0, 0x1
    sh a0, 0x4(s0)
    sw v1, 0x1AC(sp)
    b L0041EEC8
    sw v1, 0x1BC(sp)
L0041EE1C:
    jal func_001F9D00
    addiu a1, s0, 0xC0
    lwc1 $f12, 0x1A8(s0)
    jal func_001F81F0
    addiu a0, sp, 0x60
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L0041EEB8
    sw v1, 0x6C(sp)
    addiu a0, zero, 0x180
    jal func_000D6BD0
    daddu s2, zero, zero
    daddu s1, v0, zero
    beqz s1, L0041EE78
    nop
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s0, 0xC0
    lw a2, 0x1A0(s0)
    daddu a0, s1, zero
    addiu a1, sp, 0x50
    jal GimRingGet_Construct
    addiu s2, zero, 0x1
L0041EE78:
    beql s2, zero, L0041EE90
    daddu a0, s0, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    daddu a0, s0, zero
L0041EE90:
    jal func_0041DC30
    addiu a1, zero, 0x1
    lhu a0, 0x4(s0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    ori a0, a0, 0x1
    sh a0, 0x4(s0)
    sw v1, 0x1AC(sp)
    b L0041EEC8
    sw v1, 0x1BC(sp)
L0041EEB8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
L0041EEC8:
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

