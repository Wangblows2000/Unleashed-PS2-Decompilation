/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016E580(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00170A40(void);
extern "C" void func_00170A50(void);
extern "C" void func_001733F0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182EB0(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001834F0(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184210(void);
extern "C" void func_00184230(void);
extern "C" void func_00184270(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_001866C0(void);
extern "C" void func_001873A0(void);
extern "C" void func_00187430(void);
extern "C" void func_00190210(void);
extern "C" void func_001902D0(void);
extern "C" void func_00190340(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
#pragma schedule off
extern "C" asm void func_002DFD80(void) {
    addiu sp, sp, -0x2F0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x290
    jal func_00183250
    daddu a1, s0, zero
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    daddu a0, s1, zero
    jal func_001699C0
    addiu a1, sp, 0x280
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x1F0
    jal func_00190210
    daddu a1, s0, zero
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x280
    sw v0, 0x1EC(sp)
    jal func_001F9300
    sw v0, 0x1FC(sp)
    mov.s $f20, $f0
    jal func_00184210
    daddu a0, s0, zero
    mul.s $f21, $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1tl L002DFE70
    mov.s $f21, $f0
L002DFE70:
    jal func_00184230
    daddu a0, s0, zero
    mtc1 zero, $f1
    nop
    c.le.s $f21, $f1
    bc1t L002DFF84
    sub.s $f22, $f21, $f0
    c.le.s $f21, $f0
    bc1t L002DFF84
    nop
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2EC
    addiu a2, sp, 0x2E8
    jal func_00167510
    addiu a3, zero, 0x6
    beql v0, zero, L002DFEC4
    lwc1 $f20, -0x4CD4(gp)
    jal func_00167660
    lw a0, 0x2EC(sp)
    lwc1 $f1, 0x2E8(sp)
    mul.s $f20, $f1, $f0
L002DFEC4:
    jal func_001866C0
    daddu a0, s0, zero
    mul.s $f20, $f0, $f20
    jal func_0017F480
    daddu a0, s0, zero
    nop
    nop
    div.s $f12, $f22, $f0
    nop
    nop
    c.lt.s $f12, $f20
    bc1fl L002DFEF8
    mov.s $f12, $f20
L002DFEF8:
    addiu a0, sp, 0x1D0
    jal func_0016F6E0
    addiu a1, sp, 0x260
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x280
    sw v0, 0x1CC(sp)
    jal func_001F93C0
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x1A0
    jal func_001F93C0
    addiu a1, sp, 0x280
    addiu a0, sp, 0x270
    jal func_001F9300
    addiu a1, sp, 0x1B0
    mov.s $f12, $f0
    addiu a0, sp, 0x190
    jal func_0016F6E0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    b L002E0200
    sw v0, 0x1BC(sp)
L002DFF84:
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x170
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0x170
    jal func_001F9300
    addiu a1, sp, 0x260
    mtc1 zero, $f20
    lui v0, 0x85
    c.le.s $f0, $f20
    addiu v0, v0, -0x5D40
    bc1t L002E0064
    sw v0, 0x17C(sp)
    sub.s $f0, $f21, $f0
    c.lt.s $f20, $f0
    bc1fl L002DFFD8
    mov.s $f20, $f0
L002DFFD8:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2E4
    addiu a2, sp, 0x2E0
    jal func_00167510
    addiu a3, zero, 0x5
    beql v0, zero, L002E0004
    lwc1 $f21, -0x4CD4(gp)
    jal func_00167660
    lw a0, 0x2E4(sp)
    lwc1 $f1, 0x2E0(sp)
    mul.s $f21, $f1, $f0
L002E0004:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2DC
    addiu a2, sp, 0x2D8
    jal func_00167510
    addiu a3, zero, 0x7
    beql v0, zero, L002E0030
    lwc1 $f0, -0x4CD4(gp)
    jal func_00167660
    lw a0, 0x2DC(sp)
    lwc1 $f1, 0x2D8(sp)
    mul.s $f0, $f1, $f0
L002E0030:
    mul.s $f21, $f21, $f0
    jal func_0017F480
    daddu a0, s0, zero
    neg.s $f1, $f20
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    c.lt.s $f0, $f21
    bc1fl L002E005C
    mov.s $f0, $f21
L002E005C:
    b L002E00F4
    neg.s $f12, $f0
L002E0064:
    sub.s $f21, $f21, $f0
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2D4
    addiu a2, sp, 0x2D0
    jal func_00167510
    addiu a3, zero, 0x5
    beql v0, zero, L002E0094
    lwc1 $f20, -0x4CD4(gp)
    jal func_00167660
    lw a0, 0x2D4(sp)
    lwc1 $f1, 0x2D0(sp)
    mul.s $f20, $f1, $f0
L002E0094:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2CC
    addiu a2, sp, 0x2C8
    jal func_00167510
    addiu a3, zero, 0x7
    beql v0, zero, L002E00C0
    lwc1 $f0, -0x4CD4(gp)
    jal func_00167660
    lw a0, 0x2CC(sp)
    lwc1 $f1, 0x2C8(sp)
    mul.s $f0, $f1, $f0
L002E00C0:
    mul.s $f20, $f20, $f0
    jal func_0017F480
    daddu a0, s0, zero
    nop
    nop
    div.s $f12, $f21, $f0
    nop
    nop
    c.lt.s $f12, $f20
    bc1fl L002E00F4
    mov.s $f12, $f20
    b L002E00F4
    nop
L002E00F4:
    addiu a0, sp, 0x160
    jal func_0016F6E0
    addiu a1, sp, 0x260
    addiu a0, sp, 0x150
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x250
    jal func_00187430
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    jal func_001F93B0
    sw v0, 0x14C(sp)
    lwc1 $f1, -0x7D30(gp)
    c.lt.s $f0, $f1
    bc1fl L002E01DC
    addiu a0, sp, 0xE0
    addiu a0, sp, 0x120
    jal func_00183720
    daddu a1, s0, zero
    jal func_00182EB0
    daddu a0, s0, zero
    mov.s $f20, $f0
    jal func_001F93B0
    addiu a0, sp, 0x120
    mul.s $f20, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x110
    sw v0, 0x12C(sp)
    jal func_00184270
    daddu a1, s0, zero
    mov.s $f12, $f20
    addiu a0, sp, 0x100
    jal func_0016F6D0
    addiu a1, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    b L002E01F4
    sw v0, 0x11C(sp)
L002E01DC:
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x250
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
L002E01F4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
L002E0200:
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001835D0
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x240
    jal func_001F93C0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001835D0
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xB0
    jal func_001F93C0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x270
    mov.s $f12, $f0
    addiu a0, sp, 0x230
    jal func_0016F6D0
    addiu a1, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x230
    jal func_000ED2F0
    sw v0, 0xCC(sp)
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    daddu a0, s0, zero
    jal func_001834F0
    addiu a1, sp, 0x270
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x22C(sp)
    sw v0, 0x23C(sp)
    jal func_0017F480
    sw v0, 0x24C(sp)
    lwc1 $f12, -0x6778(gp)
    lui v0, 0x43B4
    mov.s $f15, $f0
    daddu a0, s1, zero
    mtc1 v0, $f13
    addiu a1, sp, 0x280
    mtc1 zero, $f14
    jal func_00170A50
    daddu a2, zero, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x44
    beql v0, zero, L002E03A8
    daddu a0, s0, zero
    addiu a0, sp, 0xA0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x210
    jal func_001F93C0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    jal func_001F9300
    sw v0, 0xAC(sp)
    mov.s $f21, $f0
    addiu a0, sp, 0x90
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x90
    jal func_001F9300
    addiu a1, sp, 0x210
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x45
    mov.s $f20, $f0
    jal func_001856E0
    sw v0, 0x9C(sp)
    jal func_001902D0
    daddu a0, s0, zero
    mtc1 zero, $f0
    nop
    c.lt.s $f21, $f0
    bc1t L002E0398
    nop
    c.lt.s $f20, $f0
    bc1f L002E0398
    nop
    daddu a0, s0, zero
    jal func_001856D0
    addiu a1, zero, 0x45
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x44
L002E0398:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x21C(sp)
    daddu a0, s0, zero
L002E03A8:
    jal func_001856C0
    addiu a1, zero, 0x45
    beql v0, zero, L002E0474
    daddu a0, s1, zero
    jal func_00190340
    daddu a0, s0, zero
    beql v0, zero, L002E0468
    daddu a0, s0, zero
    addiu a0, sp, 0x80
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x200
    jal func_001F93C0
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_00183250
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x70
    jal func_001F9300
    addiu a1, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    mov.s $f20, $f0
    jal func_00183250
    sw v0, 0x7C(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x50
    jal func_0016F6E0
    addiu a1, sp, 0x200
    addiu a0, sp, 0x40
    addiu a1, sp, 0x60
    jal func_000ED2F0
    addiu a2, sp, 0x50
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    b L002E0470
    sw v0, 0x20C(sp)
L002E0468:
    jal func_001856E0
    addiu a1, zero, 0x45
L002E0470:
    daddu a0, s1, zero
L002E0474:
    jal func_001733F0
    nop
    jal func_00182E50
    daddu a0, s0, zero
    beql v0, zero, L002E04C4
    daddu a0, s0, zero
    lw a1, -0x6780(gp)
    jal func_000DCC90
    addiu a0, sp, 0x2B8
    daddu a0, s0, zero
    jal func_0016E580
    addiu a1, sp, 0x2B8
    addiu a0, sp, 0x2B8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw t9, 0x0(s0)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s0, zero
    daddu a0, s0, zero
L002E04C4:
    jal func_001856C0
    addiu a1, zero, 0x23
    beqz v0, L002E0508
    nop
    lw a1, -0x677C(gp)
    jal func_000DCC90
    addiu a0, sp, 0x2A8
    daddu a0, s0, zero
    jal func_0016E580
    addiu a1, sp, 0x2A8
    addiu a0, sp, 0x2A8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw t9, 0x0(s0)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002E0508:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x27C(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x29C(sp)
    ld ra, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x2F0
}
#pragma schedule on

