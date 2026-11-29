/* ASM FALLBACK: 4 C attempts did not reproduce the original (beqz+nop vs beql delay fill and bc1tl clamp at the p3 test) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00170A40(void);
extern "C" void func_00173860(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182EB0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_00184270(void);
extern "C" void func_001866C0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F9760(void);
#pragma schedule off
extern "C" asm void func_001734B0(void) {
    addiu sp, sp, -0x1E0
    sd ra, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    daddu s4, a0, zero
    sq s2, 0x40(sp)
    daddu s3, a1, zero
    sq s1, 0x30(sp)
    daddu s2, a2, zero
    sq s0, 0x20(sp)
    daddu s1, a3, zero
    swc1 $f24, 0x10(sp)
    daddu a0, s3, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f24, $f12
    mov.s $f23, $f13
    mov.s $f22, $f14
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x1B0
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x1B0
    jal func_001F9300
    daddu a1, s2, zero
    mul.s $f21, $f0, $f24
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1t L00173548
    sw v0, 0x1BC(sp)
    b L00173550
    daddu a0, s0, zero
L00173548:
    mov.s $f21, $f0
    daddu a0, s0, zero
L00173550:
    jal func_00184230
    nop
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1D0
    mov.s $f20, $f0
    sw v0, 0x1DC(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1t L00173718
    nop
    c.le.s $f21, $f20
    bc1t L00173718
    nop
    jal func_001866C0
    daddu a0, s0, zero
    mul.s $f22, $f23, $f0
    jal func_0017F480
    daddu a0, s0, zero
    sub.s $f1, $f21, $f20
    nop
    div.s $f20, $f1, $f0
    nop
    nop
    c.lt.s $f20, $f22
    bc1fl L001735CC
    mov.s $f20, $f22
L001735CC:
    beql s1, zero, L0017367C
    daddu a1, s0, zero
    daddu a1, s2, zero
    jal func_001F93C0
    addiu a0, sp, 0x1A0
    mov.s $f12, $f20
    addiu a0, sp, 0x190
    jal func_0016F6E0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x170
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    jal func_0016E680
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x1C0
    jal func_001F93C0
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    jal func_001F9300
    sw v0, 0x17C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x160
    jal func_0016F6E0
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0x150
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    b L001737FC
    sw v0, 0x1CC(sp)
L0017367C:
    jal func_0016E680
    addiu a0, sp, 0x140
    mov.s $f12, $f20
    addiu a0, sp, 0x130
    jal func_0016F6E0
    addiu a1, sp, 0x140
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    jal func_001F93C0
    sw v0, 0x14C(sp)
    daddu a1, s2, zero
    jal func_001F93C0
    addiu a0, sp, 0x100
    addiu a0, sp, 0x1D0
    jal func_001F9300
    addiu a1, sp, 0x110
    mov.s $f12, $f0
    addiu a0, sp, 0xF0
    jal func_0016F6E0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    b L001737FC
    sw v0, 0x11C(sp)
L00173718:
    beqz s1, L00173740
    nop
    jal func_001F93A0
    daddu a0, s2, zero
    mul.s $f21, $f0, $f24
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1tl L00173740
    mov.s $f21, $f0
L00173740:
    daddu a1, s3, zero
    addiu a0, sp, 0xD0
    mov.s $f12, $f21
    jal func_00173860
    mov.s $f13, $f22
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    jal func_001F93B0
    sw v0, 0xDC(sp)
    lwc1 $f1, -0x7D30(gp)
    c.lt.s $f0, $f1
    bc1f L001737FC
    nop
    addiu a0, sp, 0xB0
    jal func_00183720
    daddu a1, s0, zero
    jal func_00182EB0
    daddu a0, s0, zero
    mov.s $f20, $f0
    jal func_001F93B0
    addiu a0, sp, 0xB0
    mul.s $f20, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    addiu a0, sp, 0xA0
    jal func_00184270
    sw v0, 0xBC(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
L001737FC:
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    jal func_001F9760
    sw v0, 0xC(s4)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x1DC(sp)
    ld ra, 0x70(sp)
    lwc1 $f24, 0x10(sp)
    lq s4, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

