/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_0016DF00(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184120(void);
extern "C" void func_00184130(void);
extern "C" void func_001841A0(void);
extern "C" void func_001841B0(void);
extern "C" void func_00184920(void);
extern "C" void func_001856C0(void);
extern "C" void func_00189010(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F8E60(void);
extern "C" void func_001F9290(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA0E0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_001701F0(void) {
    addiu sp, sp, -0x3B0
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f22, $f12
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x3A0
    jal func_001835D0
    daddu a1, s0, zero
    jal func_00184120
    daddu a0, s0, zero
    lwc1 $f0, 0x0(v0)
    addiu a0, sp, 0x200
    daddu a1, s0, zero
    swc1 $f0, 0x390(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x394(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x398(sp)
    lwc1 $f0, 0xC(v0)
    jal func_00189010
    swc1 $f0, 0x39C(sp)
    addiu a0, sp, 0x380
    jal func_0016FF70
    addiu a1, sp, 0x200
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    daddu a0, s0, zero
    sw v1, 0x20C(sp)
    addiu a1, zero, 0x6
    sw v1, 0x37C(sp)
    sw v0, 0x374(sp)
    sw zero, 0x370(sp)
    jal func_001856C0
    sw zero, 0x378(sp)
    bnel v0, zero, L0017063C
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x1
    beql v0, zero, L00170330
    lui v0, 0x3F00
    addiu a0, sp, 0x1F0
    jal func_00183250
    daddu a1, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0x1EC(sp)
    addiu a2, sp, 0x1F0
    lui v0, 0x3F80
    addiu a3, sp, 0x1E0
    sw v0, 0x1E8(sp)
    sw zero, 0x1E0(sp)
    jal func_001F8E60
    sw zero, 0x1E4(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x1D0
    mtc1 v0, $f12
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    addiu a1, sp, 0x390
    jal func_001F9290
    addiu a2, sp, 0x360
    lwc1 $f0, 0x1D8(sp)
    lwc1 $f2, 0x1D0(sp)
    lwc1 $f1, 0x1D4(sp)
    swc1 $f0, 0x398(sp)
    lwc1 $f0, 0x1DC(sp)
    swc1 $f2, 0x390(sp)
    swc1 $f1, 0x394(sp)
    b L0017062C
    swc1 $f0, 0x39C(sp)
L00170330:
    daddu a0, s0, zero
    lwc1 $f21, -0x7D20(gp)
    mtc1 v0, $f20
    jal func_001856C0
    addiu a1, zero, 0x4
    beql v0, zero, L00170354
    daddu a0, s0, zero
    lwc1 $f20, -0x7D3C(gp)
    daddu a0, s0, zero
L00170354:
    jal func_00184920
    nop
    beql v0, zero, L0017039C
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    beqz v0, L00170398
    nop
    jal func_00182E50
    daddu a0, s0, zero
    beqz v0, L00170398
    nop
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L00170424
    daddu a0, s0, zero
L00170398:
    daddu a0, s0, zero
L0017039C:
    jal func_00184920
    nop
    beql v0, zero, L001703E4
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beqz v0, L001703E0
    nop
    jal func_00182E50
    daddu a0, s0, zero
    beqz v0, L001703E0
    nop
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L00170420
    nop
L001703E0:
    daddu a0, s0, zero
L001703E4:
    jal func_00184920
    nop
    bnez v0, L00170420
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x36
    beqz v0, L00170420
    nop
    jal func_00182E50
    daddu a0, s0, zero
    beql v0, zero, L00170420
    lwc1 $f21, -0x7D90(gp)
    lui v0, 0x3E80
    mtc1 v0, $f20
L00170420:
    daddu a0, s0, zero
L00170424:
    jal func_00182E50
    nop
    beql v0, zero, L001704A8
    addiu a0, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x3A0
    lui v0, 0x3F80
    addiu a3, sp, 0x1C0
    sw v0, 0x1C8(sp)
    sw zero, 0x1C0(sp)
    jal func_001F8E60
    sw zero, 0x1C4(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x390
    mov.s $f12, $f20
    sw v0, 0x1CC(sp)
    jal func_001F9290
    addiu a2, sp, 0x350
    lwc1 $f0, 0x1B8(sp)
    lwc1 $f2, 0x1B0(sp)
    lwc1 $f1, 0x1B4(sp)
    swc1 $f0, 0x398(sp)
    lwc1 $f0, 0x1BC(sp)
    swc1 $f2, 0x390(sp)
    swc1 $f1, 0x394(sp)
    b L0017062C
    swc1 $f0, 0x39C(sp)
L001704A8:
    jal func_001FA1B0
    addiu a1, sp, 0x390
    addiu a0, sp, 0x340
    addiu a1, sp, 0x170
    jal func_001FA620
    addiu a2, sp, 0x370
    addiu a0, sp, 0x330
    jal func_0016E680
    daddu a1, s0, zero
    jal func_0067AFC8
    lwc1 $f12, -0x7D1C(gp)
    mov.s $f20, $f0
    addiu a0, sp, 0x340
    jal func_001F9300
    addiu a1, sp, 0x380
    c.lt.s $f0, $f20
    bc1f L0017058C
    nop
    addiu a0, sp, 0x330
    jal func_001F9300
    addiu a1, sp, 0x380
    lwc1 $f1, -0x7D18(gp)
    c.le.s $f0, $f1
    bc1t L0017058C
    nop
    addiu a0, sp, 0x150
    jal func_0016E610
    daddu a1, s0, zero
    lwc1 $f0, -0x7D38(gp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x150
    jal func_001F8B20
    mul.s $f12, $f0, $f22
    lwc1 $f1, 0x160(sp)
    lui v0, 0x85
    lwc1 $f0, 0x164(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x140
    swc1 $f1, 0x320(sp)
    addiu a1, sp, 0x390
    swc1 $f0, 0x324(sp)
    addiu a2, sp, 0x320
    lwc1 $f1, 0x168(sp)
    lwc1 $f0, 0x16C(sp)
    swc1 $f1, 0x328(sp)
    jal func_001F8840
    swc1 $f0, 0x32C(sp)
    lwc1 $f0, 0x148(sp)
    lwc1 $f2, 0x140(sp)
    lwc1 $f1, 0x144(sp)
    swc1 $f0, 0x398(sp)
    lwc1 $f0, 0x14C(sp)
    swc1 $f2, 0x390(sp)
    swc1 $f1, 0x394(sp)
    b L0017061C
    swc1 $f0, 0x39C(sp)
L0017058C:
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x3A0
    lui v0, 0x3F80
    addiu a3, sp, 0x120
    sw v0, 0x128(sp)
    sw zero, 0x120(sp)
    jal func_001F8E60
    sw zero, 0x124(sp)
    lwc1 $f1, 0x130(sp)
    lui v0, 0x85
    lwc1 $f0, 0x134(sp)
    addiu v0, v0, -0x5D40
    mov.s $f12, $f21
    sw v0, 0x12C(sp)
    swc1 $f1, 0x320(sp)
    addiu a0, sp, 0x110
    swc1 $f0, 0x324(sp)
    addiu a1, sp, 0x390
    lwc1 $f1, 0x138(sp)
    addiu a2, sp, 0x320
    lwc1 $f0, 0x13C(sp)
    swc1 $f1, 0x328(sp)
    jal func_001F9290
    swc1 $f0, 0x32C(sp)
    lwc1 $f0, 0x118(sp)
    lwc1 $f2, 0x110(sp)
    lwc1 $f1, 0x114(sp)
    swc1 $f0, 0x398(sp)
    lwc1 $f0, 0x11C(sp)
    swc1 $f2, 0x390(sp)
    swc1 $f1, 0x394(sp)
    swc1 $f0, 0x39C(sp)
L0017061C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
L0017062C:
    daddu a0, s0, zero
    jal func_00184130
    addiu a1, sp, 0x390
    daddu a0, s0, zero
L0017063C:
    jal func_001841A0
    nop
    lwc1 $f0, 0x0(v0)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    swc1 $f0, 0x310(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x314(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x318(sp)
    lwc1 $f0, 0xC(v0)
    jal func_001856C0
    swc1 $f0, 0x31C(sp)
    beql v0, zero, L001707F0
    daddu a0, s0, zero
    addiu a0, sp, 0x300
    jal func_00189010
    daddu a1, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2FC(sp)
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x1
    beql v0, zero, L001706EC
    addiu a0, sp, 0xD0
    addiu a0, sp, 0x100
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0xF0
    jal func_001F93C0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    b L00170724
    sw v0, 0x10C(sp)
L001706EC:
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
L00170724:
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x300
    jal func_001F9310
    addiu a2, sp, 0x2F0
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x2F0
    jal func_001F9310
    addiu a2, sp, 0x2E0
    addiu a0, sp, 0x290
    jal func_001FA1B0
    addiu a1, sp, 0x390
    jal func_001FA0E0
    addiu a0, sp, 0x290
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0x2D0
    addiu a0, sp, 0x280
    addiu a1, sp, 0x290
    jal func_001FA620
    addiu a2, sp, 0xA0
    lui v0, 0x85
    sw zero, 0x284(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x280(sp)
    lwc1 $f13, 0x288(sp)
    jal func_0067B4B8
    sw v0, 0xAC(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x90
    jal func_001F8B20
    addiu a1, sp, 0x380
    lwc1 $f0, 0x98(sp)
    daddu a0, s0, zero
    lwc1 $f2, 0x90(sp)
    addiu a1, sp, 0x310
    lwc1 $f1, 0x94(sp)
    daddu a2, zero, zero
    swc1 $f0, 0x318(sp)
    lwc1 $f0, 0x9C(sp)
    swc1 $f2, 0x310(sp)
    swc1 $f1, 0x314(sp)
    jal func_001841B0
    swc1 $f0, 0x31C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
    sw v0, 0x2FC(sp)
    b L001709F0
    sw v0, 0x30C(sp)
L001707F0:
    jal func_001856C0
    addiu a1, zero, 0x5
    bnel v0, zero, L001709F4
    addiu a0, sp, 0x210
    jal func_00184920
    daddu a0, s0, zero
    beqz v0, L00170820
    nop
    jal func_00182E50
    daddu a0, s0, zero
    beqz v0, L001709F0
    nop
L00170820:
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x1
    beql v0, zero, L0017087C
    lui v0, 0x40A0
    addiu a0, sp, 0x80
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0x70
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f20, -0x7D3C(gp)
    sw v0, 0x7C(sp)
    b L00170984
    sw v0, 0x8C(sp)
L0017087C:
    lwc1 $f21, -0x7DE0(gp)
    mtc1 v0, $f20
    jal func_00184920
    daddu a0, s0, zero
    beql v0, zero, L001708E4
    addiu a0, sp, 0x230
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    bnez v0, L001708E0
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x33
    bnez v0, L001708E0
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beqz v0, L001708E0
    nop
    lui v0, 0x3F80
    mtc1 v0, $f21
    nop
    mov.s $f20, $f21
L001708E0:
    addiu a0, sp, 0x230
L001708E4:
    jal func_001FA1B0
    addiu a1, sp, 0x390
    jal func_001FA0E0
    addiu a0, sp, 0x230
    addiu a0, sp, 0x60
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x50
    addiu a1, sp, 0x230
    jal func_001FA620
    addiu a2, sp, 0x60
    addiu a0, sp, 0x40
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    sw zero, 0x274(sp)
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
    jal func_001F93A0
    sw v0, 0x6C(sp)
    nop
    nop
    div.s $f2, $f0, $f20
    lui v0, 0x3F80
    lwc1 $f0, -0x7D3C(gp)
    mtc1 v0, $f1
    nop
    sub.s $f0, $f2, $f0
    c.lt.s $f1, $f0
    bc1fl L0017096C
    mov.s $f1, $f0
L0017096C:
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00170980
    mov.s $f0, $f1
L00170980:
    mul.s $f20, $f21, $f0
L00170984:
    lwc1 $f13, 0x278(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x270(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x220
    jal func_001F8B20
    addiu a1, sp, 0x380
    mov.s $f12, $f20
    addiu a0, sp, 0x30
    addiu a1, sp, 0x310
    jal func_001F9290
    addiu a2, sp, 0x220
    lwc1 $f0, 0x38(sp)
    daddu a0, s0, zero
    lwc1 $f2, 0x30(sp)
    addiu a1, sp, 0x310
    lwc1 $f1, 0x34(sp)
    daddu a2, zero, zero
    swc1 $f0, 0x318(sp)
    lwc1 $f0, 0x3C(sp)
    swc1 $f2, 0x310(sp)
    swc1 $f1, 0x314(sp)
    jal func_001841B0
    swc1 $f0, 0x31C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x27C(sp)
L001709F0:
    addiu a0, sp, 0x210
L001709F4:
    addiu a1, sp, 0x390
    jal func_001F8840
    addiu a2, sp, 0x310
    daddu a0, s0, zero
    jal func_0016DF00
    addiu a1, sp, 0x210
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
    sw v1, 0x3AC(sp)
    ld ra, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x10(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x3B0
}
#pragma schedule on

