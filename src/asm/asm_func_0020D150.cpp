/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016E4F0(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_00170090(void);
extern "C" void func_001701F0(void);
extern "C" void func_00170A40(void);
extern "C" void func_0017F480(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183560(void);
extern "C" void func_001835D0(void);
extern "C" void func_001835F0(void);
extern "C" void func_00183720(void);
extern "C" void func_001837D0(void);
extern "C" void func_00183F10(void);
extern "C" void func_001859B0(void);
extern "C" void func_00187340(void);
extern "C" void func_00187B60(void);
extern "C" void func_00188F90(void);
extern "C" void func_001DC820(void);
extern "C" void func_001DCE00(void);
extern "C" void func_001DCE50(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_002119A0(void);
extern "C" void func_002119F0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_002131B0(void);
extern "C" void func_002382E0(void);
extern "C" void func_00238390(void);
extern "C" void func_002383A0(void);
extern "C" void func_00238420(void);
extern "C" void func_00238430(void);
extern "C" void func_00238480(void);
extern "C" void func_002385B0(void);
extern "C" void func_00238C50(void);
extern "C" void func_00290550(void);
#pragma schedule off
extern "C" asm void func_0020D150(void) {
    addiu sp, sp, -0x390
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s3, v0, zero
    addiu a0, sp, 0x388
    jal func_001DC820
    daddu a1, s3, zero
    lw s0, 0x38C(sp)
    beqz s0, L0020D1D4
    lw s1, 0x388(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020D1D4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020D1D4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0020D1D4:
    jal func_00187340
    daddu a0, s3, zero
    daddu s0, v0, zero
    jal func_0017F480
    daddu a0, s3, zero
    daddu a1, s0, zero
    addiu a0, sp, 0x270
    jal func_0016F6D0
    mov.s $f12, $f0
    daddu a0, s3, zero
    jal func_00183560
    addiu a1, sp, 0x270
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    sw v0, 0x27C(sp)
    jal func_001F94C0
    sw v0, 0x37C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x36C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x35C(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x370
    addiu a2, sp, 0x360
    jal func_002383A0
    addiu a3, sp, 0x350
    addiu a0, sp, 0x340
    addiu a1, sp, 0x350
    jal func_001F9310
    addiu a2, sp, 0x360
    addiu a0, sp, 0x330
    jal func_00183720
    daddu a1, s3, zero
    jal func_001DCE00
    daddu a0, s3, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x320
    jal func_00183250
    daddu a1, s3, zero
    addiu a0, sp, 0x260
    jal func_001F93C0
    addiu a1, sp, 0x350
    addiu a0, sp, 0x260
    jal func_001F9300
    addiu a1, sp, 0x320
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    sw v0, 0x26C(sp)
    lwc1 $f0, 0xC(s0)
    c.lt.s $f20, $f0
    bc1f L0020D36C
    nop
    addiu a0, sp, 0x250
    jal func_001F93C0
    addiu a1, sp, 0x350
    mov.s $f12, $f20
    addiu a0, sp, 0x240
    jal func_0016F6D0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x320
    jal func_001F92F0
    addiu a1, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x350
    sw v0, 0x24C(sp)
    jal func_001F93C0
    sw v0, 0x25C(sp)
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x220
    jal func_0016F6D0
    addiu a1, sp, 0x230
    addiu a0, sp, 0x320
    jal func_001F92E0
    addiu a1, sp, 0x220
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    sw v0, 0x22C(sp)
    jal func_001832D0
    sw v0, 0x23C(sp)
    addiu a0, sp, 0x210
    jal func_00183720
    daddu a1, s3, zero
    addiu a0, sp, 0x200
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x210
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
L0020D36C:
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x32C(sp)
    jal func_00238C50
    addiu a2, sp, 0x330
    jal func_0017F480
    daddu a0, s3, zero
    lwc1 $f1, 0x310(sp)
    daddu a0, s1, zero
    jal func_002382E0
    mul.s $f12, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x30C(sp)
    jal func_00238420
    daddu a0, s1, zero
    mov.s $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1t L0020D3E8
    daddu s2, zero, zero
    jal func_00238390
    daddu a0, s1, zero
    c.lt.s $f20, $f0
    bc1tl L0020D4A0
    daddu a0, s1, zero
L0020D3E8:
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2FC(sp)
    addiu a0, sp, 0x2E0
    jal func_0016DE60
    daddu a1, s3, zero
    daddu a0, s1, zero
    jal func_00238430
    addiu a1, sp, 0x2F0
    lwc1 $f12, 0x310(sp)
    addiu a0, sp, 0x1F0
    jal func_0016F6D0
    addiu a1, sp, 0x2F0
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x1E0
    jal func_0016F6D0
    addiu a1, sp, 0x1F0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x2E0
    jal func_000ED300
    addiu a2, sp, 0x1E0
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x2E0
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    jal func_000DB420
    sw v0, 0x1FC(sp)
    lui v0, 0x85
    daddiu s2, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x1BC(sp)
    sw v0, 0x2EC(sp)
    b L0020D4A8
    sw v0, 0x2FC(sp)
L0020D4A0:
    jal func_00238480
    addiu a1, sp, 0x300
L0020D4A8:
    jal func_0016E550
    daddu a0, s3, zero
    lw a0, 0xD0(s3)
    lw t9, 0x1C(a0)
    lw t9, 0x8C(t9)
    jalr ra, t9
    daddu s0, v0, zero
    jal func_00290550
    addiu a0, v0, 0x20
    beql v0, zero, L0020D5F8
    addiu a0, sp, 0xF0
    lw a0, 0xD0(s3)
    lw t9, 0x1C(a0)
    lw t9, 0x8C(t9)
    jalr ra, t9
    nop
    addiu a1, v0, 0x20
    jal func_0016E4F0
    addiu a0, sp, 0x2D0
    lwc1 $f0, 0x2D8(sp)
    addiu a0, sp, 0x160
    daddu a1, s3, zero
    neg.s $f0, $f0
    jal func_0016DF10
    swc1 $f0, 0x2D8(sp)
    addiu a0, sp, 0x170
    jal func_001FA1B0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x150
    addiu a1, sp, 0x170
    jal func_001FA620
    addiu a2, sp, 0x2D0
    addiu a0, sp, 0x140
    addiu a1, sp, 0x2D0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x14C(sp)
    jal func_001835D0
    sw v0, 0x15C(sp)
    daddu a0, s0, zero
    jal func_00212E30
    addiu a1, sp, 0x130
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    jal func_00212DD0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x120
    jal func_0016DF10
    daddu a1, s3, zero
    daddu a0, s0, zero
    jal func_00211690
    addiu a1, sp, 0x120
    daddu a0, s0, zero
    jal func_002119A0
    addiu a1, sp, 0x2D0
    jal func_00188F90
    daddu a0, s3, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s0, zero
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    jal func_0020F470
    daddu a0, s0, zero
    addiu a0, sp, 0x110
    jal func_00212E20
    daddu a1, s0, zero
    addiu a0, sp, 0x100
    addiu a1, sp, 0x370
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0xF0
L0020D5F8:
    addiu a1, sp, 0x300
    jal func_000ED2F0
    addiu a2, sp, 0x370
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x2C0
    jal func_0016F6F0
    addiu a1, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_001835D0
    sw v0, 0xFC(sp)
    daddu a0, s0, zero
    jal func_00212E30
    addiu a1, sp, 0xE0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    jal func_00212DD0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xD0
    jal func_0016DF10
    daddu a1, s3, zero
    daddu a0, s0, zero
    jal func_00211690
    addiu a1, sp, 0xD0
    daddu a0, s0, zero
    jal func_002119A0
    addiu a1, sp, 0x2C0
    jal func_00188F90
    daddu a0, s3, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s0, zero
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    jal func_0020F470
    daddu a0, s0, zero
    addiu a0, sp, 0xC0
    jal func_002119F0
    daddu a1, s0, zero
    daddu a0, s3, zero
    jal func_001832D0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    jal func_00212E20
    sw v0, 0xCC(sp)
    daddu a0, s3, zero
    jal func_0016DE50
    addiu a1, sp, 0xB0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x360
    jal func_001835F0
    sw v0, 0xBC(sp)
    addiu a0, sp, 0xA0
    jal func_0016DE60
    daddu a1, s3, zero
    jal func_001F93A0
    addiu a0, sp, 0x330
    daddu a0, s1, zero
    addiu a1, sp, 0xA0
    mov.s $f12, $f0
    jal func_002385B0
    daddu a2, zero, zero
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sb zero, 0x280(sp)
    sw v1, 0xAC(sp)
    sw v0, 0x294(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x2AC(sp)
    sw zero, 0x290(sp)
    sw zero, 0x298(sp)
    sw zero, 0x2A0(sp)
    sw zero, 0x2A4(sp)
    beqz s2, L0020D760
    sw zero, 0x2A8(sp)
    b L0020D768
    sb zero, 0x280(sp)
L0020D760:
    addiu v0, zero, 0x1
    sb v0, 0x280(sp)
L0020D768:
    addiu a0, sp, 0x90
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, sp, 0x360
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    daddu a0, s3, zero
    jal func_001837D0
    addiu a1, sp, 0x280
    jal func_00187B60
    daddu a0, s3, zero
    jal func_00170090
    daddu a0, s4, zero
    jal func_00183F10
    daddu a0, s3, zero
    jal func_0017F480
    daddu a0, s3, zero
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_001701F0
    mov.s $f12, $f0
    addiu a0, sp, 0x80
    jal func_0016E680
    daddu a1, s3, zero
    addiu a0, sp, 0x350
    jal func_001F9300
    addiu a1, sp, 0x80
    lui v0, 0x7C
    lwc1 $f1, 0x3388(v0)
    abs.s $f2, $f0
    c.lt.s $f2, $f1
    bc1f L0020D804
    nop
    mtc1 zero, $f12
    b L0020D830
    addiu a0, sp, 0x70
L0020D804:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0020D828
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f12
    b L0020D82C
    nop
L0020D828:
    mtc1 v0, $f12
L0020D82C:
    addiu a0, sp, 0x70
L0020D830:
    jal func_0016F6D0
    addiu a1, sp, 0x350
    daddu a0, s3, zero
    jal func_001859B0
    addiu a1, sp, 0x70
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    beqz s2, L0020D864
    sw v1, 0x8C(sp)
    daddu a0, s3, zero
    jal func_001DCE50
    addiu a1, zero, 0x1
L0020D864:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2AC(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x2CC(sp)
    sw v1, 0x30C(sp)
    sw v1, 0x31C(sp)
    sw v1, 0x33C(sp)
    sw v1, 0x34C(sp)
    sw v1, 0x35C(sp)
    sw v1, 0x36C(sp)
    sw v1, 0x37C(sp)
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x390
}
#pragma schedule on

