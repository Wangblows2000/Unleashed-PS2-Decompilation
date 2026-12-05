/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001ED790(void);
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
extern "C" void func_0027F460(void);
extern "C" void func_00303660(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_003236B0(void) {
    addiu sp, sp, -0x330
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lw a0, -0x5028(gp)
    daddu s0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x320
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    sw zero, 0x300(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x30C(sp)
    addiu v0, sp, 0x320
    beqz s1, L0032372C
    sw v0, 0x310(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x300
L0032372C:
    lw a2, 0x310(sp)
    addiu a0, sp, 0x200
    jal func_000DB420
    addiu a1, sp, 0x320
    lw v0, -0x5028(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x2C0
    sw v1, 0x20C(sp)
    jal func_001FA490
    addiu a1, v0, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xA0
    jal func_001F9760
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    jal func_001F9760
    sw v0, 0x2AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xC0
    jal func_001F9760
    sw v0, 0x29C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xD0
    jal func_001F9760
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x280
    jal func_000ED2F0
    addiu a2, sp, 0x290
    jal func_001F93A0
    addiu a0, sp, 0x1F0
    mtc1 zero, $f1
    nop
    c.eq.s $f1, $f0
    bc1t L003237E8
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L003237E8:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L0032381C
    sw v0, 0x1FC(sp)
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, s2, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00323950
    sw v0, 0x1EC(sp)
L0032381C:
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x2A0
    jal func_000ED2F0
    addiu a2, sp, 0x290
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x280
    jal func_000ED2F0
    addiu a2, sp, 0x290
    addiu a0, sp, 0x1B0
    jal func_001F93C0
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x280
    jal func_000ED2F0
    addiu a2, sp, 0x290
    addiu a0, sp, 0x1D0
    jal func_001F9300
    addiu a1, sp, 0x1B0
    mov.s $f20, $f0
    jal func_001F93A0
    addiu a0, sp, 0x1A0
    nop
    nop
    div.s $f20, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1f L003238C4
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, s2, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00323950
    sw v0, 0x19C(sp)
L003238C4:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1fl L003238FC
    sub.s $f12, $f0, $f20
    addiu a0, sp, 0x180
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, s2, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00323950
    sw v0, 0x18C(sp)
L003238FC:
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, s2, 0xA0
    mov.s $f12, $f20
    addiu a0, sp, 0x160
    jal func_0016F6D0
    addiu a1, s2, 0xB0
    addiu a0, sp, 0x150
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0x160
    addiu a0, sp, 0x140
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
L00323950:
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lw v0, 0x5C(s2)
    bnel v0, zero, L00323A24
    lui a1, 0x7C
    lw v0, 0x8C(s2)
    bnel v0, zero, L003239D8
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x90
    jal func_00517E30
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x320
    jal func_000ED300
    addiu a2, sp, 0x130
    addiu a0, sp, 0x110
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    b L00323ADC
    sw v0, 0x13C(sp)
L003239D8:
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x90
    jal func_00517E30
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x2C0
    jal func_001FA590
    addiu a2, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    b L00323ADC
    sw v0, 0x10C(sp)
L00323A24:
    addiu a0, sp, 0x230
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x84(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x230
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x80(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x230
    addiu a0, sp, 0x2B0
    jal func_001F94F0
    addiu a1, sp, 0x320
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    swc1 $f0, 0xD8(sp)
    sw v0, 0xDC(sp)
    addiu a2, sp, 0xD0
    sw zero, 0xD0(sp)
    jal func_001FA590
    sw zero, 0xD4(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2B0
    sw v0, 0xDC(sp)
    jal func_000ED300
    addiu a2, sp, 0x220
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0x22C(sp)
L00323ADC:
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x214(sp)
    sw v1, 0x21C(sp)
    addiu a0, sp, 0xA0
    sw v1, 0xAC(sp)
    addiu a1, sp, 0x2B0
    sw zero, 0x210(sp)
    jal func_001F9760
    sw zero, 0x218(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    jal func_001F9760
    sw v0, 0x9C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    jal func_001F9760
    sw v0, 0x8C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    daddu a0, s0, zero
    addiu a1, sp, 0xA0
    addiu a2, sp, 0x90
    jal func_0027F460
    addiu a3, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2B0
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F9760
    sw v0, 0x7C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    jal func_001F9760
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    jal func_001F9760
    sw v0, 0x5C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    daddu a0, s0, zero
    addiu a1, sp, 0x70
    mov.s $f12, $f0
    addiu a2, sp, 0x60
    jal func_00303660
    addiu a3, sp, 0x50
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0x30C(sp)
    sw a0, 0x5C(sp)
    sw a0, 0x6C(sp)
    sw a0, 0x7C(sp)
    sw a0, 0x21C(sp)
    sw a0, 0x27C(sp)
    sw a0, 0x2BC(sp)
    sw a0, 0x32C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x330
}
#pragma schedule on

