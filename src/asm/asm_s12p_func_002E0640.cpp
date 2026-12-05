/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016E580(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00175B40(void);
extern "C" void func_00175BB0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183560(void);
extern "C" void func_00183720(void);
extern "C" void func_00184120(void);
extern "C" void func_001841B0(void);
extern "C" void func_00184210(void);
extern "C" void func_00184230(void);
extern "C" void func_00184270(void);
extern "C" void func_001873A0(void);
extern "C" void func_00187430(void);
extern "C" void func_0018AE20(void);
extern "C" void func_0018B3B0(void);
extern "C" void func_0018B3C0(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA0E0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_002E0640(void) {
    addiu sp, sp, -0x230
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00175BB0
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x200
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(sp)
    daddu a0, s1, zero
    jal func_001699C0
    addiu a1, sp, 0x200
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s0, zero
    jal func_00184230
    daddu a0, s0, zero
    jal func_00184120
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA1B0
    addiu a0, sp, 0x1C0
    jal func_001FA0E0
    addiu a0, sp, 0x1C0
    addiu a0, sp, 0x1B0
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1C0
    jal func_001FA620
    addiu a2, sp, 0x1B0
    lwc1 $f13, 0x1A8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x1A0(sp)
    mov.s $f21, $f0
    addiu a0, sp, 0x160
    jal func_0016E610
    daddu a1, s0, zero
    addiu a0, sp, 0x200
    jal func_001F9300
    addiu a1, sp, 0x160
    neg.s $f2, $f0
    daddu a0, s0, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, -0x6770(gp)
    mul.s $f0, $f1, $f0
    jal func_0017F480
    mul.s $f20, $f0, $f2
    mtc1 zero, $f1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    adda.s $f1, $f21
    sw v1, 0x16C(sp)
    madd.s $f12, $f20, $f0
    sw v1, 0x15C(sp)
    addiu a0, sp, 0x190
    sw v0, 0x154(sp)
    addiu a1, sp, 0x150
    sw zero, 0x150(sp)
    jal func_001F8B20
    sw zero, 0x158(sp)
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    sw v0, 0x15C(sp)
    jal func_001841B0
    addiu a2, zero, 0x1
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    jal func_0018AE20
    sw v0, 0x1BC(sp)
    lw a0, 0x114(s0)
    mov.s $f20, $f0
    addiu a1, sp, 0x22C
    addiu a2, sp, 0x228
    jal func_00167510
    addiu a3, zero, 0x48
    beql v0, zero, L002E07C0
    lwc1 $f12, -0x4CD0(gp)
    jal func_00167660
    lw a0, 0x22C(sp)
    lwc1 $f1, 0x228(sp)
    mul.s $f12, $f1, $f0
L002E07C0:
    jal func_0018B3B0
    daddu a0, s0, zero
    mul.s $f21, $f20, $f0
    addiu a0, sp, 0x140
    jal func_00183720
    daddu a1, s0, zero
    jal func_001F93A0
    addiu a0, sp, 0x140
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_0017F480
    sw v0, 0x14C(sp)
    nop
    nop
    div.s $f0, $f20, $f0
    nop
    nop
    c.lt.s $f0, $f21
    bc1fl L002E0818
    mov.s $f0, $f21
L002E0818:
    neg.s $f20, $f0
    addiu a0, sp, 0x130
    jal func_00184270
    daddu a1, s0, zero
    mov.s $f12, $f20
    addiu a0, sp, 0x180
    jal func_0016F6D0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x13C(sp)
    jal func_00187430
    addiu a2, sp, 0x180
    addiu a0, sp, 0x110
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x11C(sp)
    jal func_0016E680
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xF0
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x180
    jal func_001F9300
    addiu a1, sp, 0x100
    mtc1 zero, $f12
    nop
    c.lt.s $f12, $f0
    bc1fl L002E08AC
    mov.s $f12, $f0
L002E08AC:
    addiu a0, sp, 0xE0
    jal func_0016F6E0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0x180
    jal func_001F92F0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_0017F480
    sw v0, 0x10C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0x180
    daddu a0, s0, zero
    jal func_00183560
    addiu a1, sp, 0xD0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x170
    sw v0, 0xDC(sp)
    addiu a1, a1, 0x2DD0
    sw v0, 0x18C(sp)
    jal func_001F9760
    sw v0, 0x17C(sp)
    addiu a0, sp, 0xC0
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0xC0
    jal func_001F9300
    addiu a1, sp, 0x200
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_00184210
    sw v0, 0xCC(sp)
    mul.s $f21, $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1tl L002E0968
    mov.s $f21, $f0
L002E0968:
    jal func_00184230
    daddu a0, s0, zero
    mov.s $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1tl L002E0A60
    daddu a0, s0, zero
    c.le.s $f21, $f20
    bc1t L002E0A5C
    nop
    lwc1 $f22, -0x676C(gp)
    jal func_0017F480
    daddu a0, s0, zero
    sub.s $f1, $f21, $f20
    nop
    div.s $f20, $f1, $f0
    nop
    nop
    c.lt.s $f20, $f22
    bc1fl L002E09C0
    mov.s $f20, $f22
L002E09C0:
    addiu a0, sp, 0xB0
    jal func_0016E680
    daddu a1, s0, zero
    mov.s $f12, $f20
    addiu a0, sp, 0xA0
    jal func_0016F6E0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x200
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F93C0
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x70
    jal func_001F93C0
    addiu a1, sp, 0x200
    addiu a0, sp, 0x170
    jal func_001F9300
    addiu a1, sp, 0x80
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6E0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
L002E0A5C:
    daddu a0, s0, zero
L002E0A60:
    jal func_0017F480
    nop
    mov.s $f12, $f0
    addiu a0, sp, 0x40
    jal func_0016F6D0
    addiu a1, sp, 0x170
    daddu a0, s0, zero
    jal func_00183560
    addiu a1, sp, 0x40
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    jal func_0018B3C0
    sw v0, 0x4C(sp)
    jal func_00175B40
    daddu a0, s1, zero
    jal func_00182E50
    daddu a0, s0, zero
    bnez v0, L002E0AD4
    nop
    lw a1, -0x6774(gp)
    jal func_000DCC90
    addiu a0, sp, 0x218
    daddu a0, s0, zero
    jal func_0016E580
    addiu a1, sp, 0x218
    addiu a0, sp, 0x218
    jal func_000D2760
    addiu a1, zero, -0x1
L002E0AD4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x17C(sp)
    sw v1, 0x20C(sp)
    ld ra, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

