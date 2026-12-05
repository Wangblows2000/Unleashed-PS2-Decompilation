/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00170A40(void);
extern "C" void func_00170A50(void);
extern "C" void func_001734B0(void);
extern "C" void func_00173A10(void);
extern "C" void func_0017F480(void);
extern "C" void func_001834F0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_00184270(void);
extern "C" void func_001856C0(void);
extern "C" void func_001866C0(void);
extern "C" void func_00187430(void);
extern "C" void func_001E6A40(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0042EFF0(void);
extern "C" void func_0042F4B0(void);
extern "C" void func_0042F4F0(void);
extern "C" void func_0042F8A0(void);
#pragma schedule off
extern "C" asm void func_0042F0F0(void) {
    addiu sp, sp, -0x160
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f22, $f12
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_001E6A40
    daddu a0, s1, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    daddu a0, s1, zero
    jal func_0016E880
    addiu a1, sp, 0x150
    lwc1 $f12, -0x5EDC(gp)
    jal func_00173A10
    daddu a0, s2, zero
    jal func_0042F4B0
    daddu a0, s2, zero
    mov.s $f21, $f0
    addiu a0, sp, 0x120
    jal func_00183720
    daddu a1, s1, zero
    addiu a0, sp, 0x110
    jal func_0016E610
    daddu a1, s1, zero
    addiu a0, sp, 0x120
    jal func_001F9300
    addiu a1, sp, 0x110
    mov.s $f20, $f0
    lui v0, 0x85
    mtc1 zero, $f0
    addiu v0, v0, -0x5D40
    c.le.s $f20, $f0
    sw v0, 0x11C(sp)
    bc1t L0042F1D8
    sw v0, 0x12C(sp)
    jal func_0017F480
    daddu a0, s1, zero
    nop
    nop
    div.s $f0, $f20, $f0
    nop
    nop
    c.lt.s $f0, $f21
    bc1fl L0042F1D0
    mov.s $f0, $f21
L0042F1D0:
    b L0042F208
    neg.s $f20, $f0
L0042F1D8:
    jal func_0017F480
    daddu a0, s1, zero
    neg.s $f1, $f20
    nop
    div.s $f20, $f1, $f0
    nop
    nop
    c.lt.s $f20, $f21
    bc1fl L0042F208
    mov.s $f20, $f21
    b L0042F208
    nop
L0042F208:
    addiu a0, sp, 0x100
    jal func_0016E610
    daddu a1, s1, zero
    mov.s $f12, $f20
    addiu a0, sp, 0x140
    jal func_0016F6D0
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x10C(sp)
    jal func_00187430
    addiu a2, sp, 0x140
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    jal func_0017F480
    sw v0, 0xFC(sp)
    mov.s $f12, $f0
    daddu a0, s1, zero
    jal func_001834F0
    addiu a1, sp, 0x140
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    sw v0, 0x14C(sp)
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x13C(sp)
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    bnel v0, zero, L0042F344
    addiu a0, sp, 0x90
    lw v0, 0x14(s0)
    bnel v0, zero, L0042F300
    lui v0, 0x3F80
    lui v0, 0x3F80
    addiu a0, sp, 0xD0
    mtc1 v0, $f13
    daddu a1, s2, zero
    mov.s $f12, $f22
    addiu a2, sp, 0x150
    addiu a3, zero, 0x1
    jal func_001734B0
    mov.s $f14, $f13
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    b L0042F388
    sw v0, 0xDC(sp)
L0042F300:
    addiu a0, sp, 0xB0
    mtc1 v0, $f13
    daddu a1, s2, zero
    mov.s $f12, $f22
    addiu a2, sp, 0x150
    addiu a3, zero, 0x1
    jal func_0042F4F0
    mov.s $f14, $f13
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    b L0042F388
    sw v0, 0xBC(sp)
L0042F344:
    jal func_0016E680
    daddu a1, s1, zero
    jal func_001866C0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x80
    jal func_0016F6E0
    addiu a1, sp, 0x90
    addiu a0, sp, 0x70
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
L0042F388:
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    daddu a0, s1, zero
    jal func_001834F0
    addiu a1, sp, 0x130
    jal func_00184230
    daddu a0, s1, zero
    daddu a0, s2, zero
    jal func_0042EFF0
    mov.s $f12, $f0
    mov.s $f21, $f0
    addiu a0, sp, 0x60
    jal func_00184270
    daddu a1, s1, zero
    addiu a0, sp, 0x50
    jal func_0016E680
    daddu a1, s1, zero
    addiu a0, sp, 0x60
    jal func_001F9300
    addiu a1, sp, 0x50
    mtc1 zero, $f20
    nop
    c.le.s $f20, $f0
    bc1tl L0042F3F0
    mov.s $f20, $f0
L0042F3F0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    lw v0, 0x14(s0)
    bnel v0, zero, L0042F444
    daddu a0, s1, zero
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f15, $f0
    daddu a0, s2, zero
    lwc1 $f1, -0x7E84(gp)
    addiu a1, sp, 0x150
    lwc1 $f0, -0x5EF4(gp)
    addiu a2, zero, 0x1
    mul.s $f14, $f21, $f20
    mul.s $f13, $f1, $f0
    jal func_00170A50
    mov.s $f12, $f21
    b L0042F474
    nop
L0042F444:
    jal func_0017F480
    nop
    mov.s $f15, $f0
    daddu a0, s2, zero
    lwc1 $f1, -0x7E84(gp)
    addiu a1, sp, 0x150
    lwc1 $f0, -0x5EF4(gp)
    addiu a2, zero, 0x1
    mul.s $f14, $f21, $f20
    mul.s $f13, $f1, $f0
    jal func_0042F8A0
    mov.s $f12, $f21
L0042F474:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    sw v1, 0x15C(sp)
    ld ra, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

