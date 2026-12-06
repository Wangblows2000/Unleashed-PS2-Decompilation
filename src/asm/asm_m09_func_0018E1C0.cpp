/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001904B0(void);
extern "C" void func_00190510(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B2A0(void);
extern "C" void func_0067B4A0(void);
#pragma schedule off
extern "C" asm void func_0018E1C0(void) {
    addiu sp, sp, -0x250
    sd ra, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    daddu s5, a3, zero
    sq s3, 0x50(sp)
    daddu s4, a0, zero
    sq s2, 0x40(sp)
    daddu s3, a1, zero
    sq s1, 0x30(sp)
    daddu s2, a2, zero
    sq s0, 0x20(sp)
    daddu s1, t0, zero
    swc1 $f25, 0x14(sp)
    daddu s0, t1, zero
    swc1 $f24, 0x10(sp)
    addiu a1, sp, 0x24C
    swc1 $f23, 0xC(sp)
    addiu a2, sp, 0x248
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0x114(a0)
    jal func_00167510
    addiu a3, zero, 0x5D
    beql v0, zero, L0018E244
    lwc1 $f20, -0x5124(gp)
    jal func_00167660
    lw a0, 0x24C(sp)
    lwc1 $f1, 0x248(sp)
    b L0018E244
    mul.s $f20, $f1, $f0
    lwc1 $f20, -0x5124(gp)
L0018E244:
    lw a0, 0x114(s4)
    addiu a1, sp, 0x244
    addiu a2, sp, 0x240
    jal func_00167510
    addiu a3, zero, 0x5E
    beql v0, zero, L0018E278
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x244(sp)
    lwc1 $f1, 0x240(sp)
    b L0018E278
    mul.s $f1, $f1, $f0
    lwc1 $f1, -0x5124(gp)
L0018E278:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067B2A0
    mul.s $f12, $f0, $f1
    lwc1 $f2, -0x7EE4(gp)
    daddu a0, s1, zero
    mtc1 zero, $f1
    daddu a1, s0, zero
    adda.s $f1, $f2
    jal func_001F9300
    madd.s $f21, $f20, $f0
    lwc1 $f1, -0x7E14(gp)
    c.le.s $f0, $f1
    bc1tl L0018E2FC
    addiu a0, sp, 0x220
    daddu a1, s2, zero
    jal func_001F9300
    daddu a0, s0, zero
    daddu a0, s3, zero
    daddu a1, s0, zero
    jal func_001F9300
    neg.s $f20, $f0
    add.s $f0, $f20, $f0
    lui v1, 0x3F00
    abs.s $f1, $f0
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L0018E77C
    addiu v0, zero, 0x1
    daddu v0, zero, zero
    b L0018E780
    ld ra, 0x80(sp)
    addiu a0, sp, 0x220
L0018E2FC:
    daddu a1, s1, zero
    jal func_001F9310
    daddu a2, s0, zero
    jal Vec3_Normalize
    addiu a0, sp, 0x220
    lui v0, 0x85
    daddu a1, s5, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x210
    jal func_001F9760
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x210
    jal func_001F9300
    addiu a1, sp, 0x220
    mov.s $f12, $f0
    addiu a0, sp, 0x150
    jal func_0016F6E0
    addiu a1, sp, 0x220
    addiu a0, sp, 0x210
    jal func_001F92F0
    addiu a1, sp, 0x150
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001F9300
    sw v0, 0x15C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(sp)
    daddu a1, s0, zero
    jal func_001F9300
    addiu a0, sp, 0x210
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L0018E3D4
    addiu a0, sp, 0x120
    addiu a0, sp, 0x140
    daddu a1, s1, zero
    jal func_001F9310
    addiu a2, sp, 0x220
    addiu a0, sp, 0x130
    addiu a1, sp, 0x200
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    b L0018E400
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x120
L0018E3D4:
    addiu a1, sp, 0x220
    jal func_001F9310
    daddu a2, s1, zero
    addiu a0, sp, 0x110
    addiu a1, sp, 0x200
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
L0018E400:
    lwc1 $f20, 0x3D0(s4)
    lwc1 $f0, -0x7DE0(gp)
    c.le.s $f20, $f0
    bc1tl L0018E420
    mov.s $f20, $f0
    b L0018E424
    lw a0, 0x114(s4)
    mov.s $f20, $f0
L0018E420:
    lw a0, 0x114(s4)
L0018E424:
    addiu a1, sp, 0x23C
    addiu a2, sp, 0x238
    jal func_00167510
    addiu a3, zero, 0x5D
    beql v0, zero, L0018E454
    lwc1 $f0, -0x5124(gp)
    jal func_00167660
    lw a0, 0x23C(sp)
    lwc1 $f1, 0x238(sp)
    b L0018E454
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x5124(gp)
L0018E454:
    add.s $f25, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1F0
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    jal func_001F9760
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x100
    addiu a1, sp, 0x200
    jal func_0016F6D0
    mov.s $f12, $f21
    addiu a0, sp, 0x1C0
    daddu a1, s3, zero
    jal func_000ED300
    addiu a2, sp, 0x100
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    daddu a2, s3, zero
    addiu a0, sp, 0xF0
    jal func_000ED2F0
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xF0
    jal func_001F9300
    addiu a1, sp, 0x200
    lui v0, 0x85
    addiu a1, sp, 0x234
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x230
    sw v0, 0xFC(sp)
    abs.s $f24, $f0
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x5D
    beql v0, zero, L0018E524
    lwc1 $f0, -0x5124(gp)
    jal func_00167660
    lw a0, 0x234(sp)
    lwc1 $f1, 0x230(sp)
    b L0018E524
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x5124(gp)
L0018E524:
    nop
    nop
    div.s $f12, $f21, $f0
    nop
    nop
    jal func_0067B4A0
    nop
    lui v0, 0x3FC0
    mtc1 v0, $f1
    jal func_0067AFC8
    mul.s $f12, $f1, $f0
    b L0018E740
    mov.s $f23, $f0
    addiu a0, sp, 0x1B0
L0018E55C:
    jal func_0016FF70
    addiu a1, sp, 0x1D0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1B0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1C0
    jal func_000ED2F0
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    sw v0, 0xEC(sp)
    jal func_0016F6D0
    mov.s $f12, $f25
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1A0
    jal func_000ED300
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    jal func_001F94C0
    sw v0, 0x16C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    daddu a0, s4, zero
    addiu a1, sp, 0x160
    addiu a2, sp, 0x1A0
    jal func_00190510
    addiu a3, sp, 0x190
    andi v0, v0, 0xFF
    beqz v0, L0018E678
    nop
    lw a1, 0x180(sp)
    jal func_001904B0
    daddu a0, s4, zero
    bnez v0, L0018E678
    nop
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    sw v0, 0xCC(sp)
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    jal func_001F9300
    sw v0, 0xBC(sp)
    mov.s $f22, $f0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0018E6B8
    sw v1, 0xAC(sp)
L0018E678:
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x17C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    b L0018E77C
    sw v1, 0x22C(sp)
L0018E6B8:
    c.lt.s $f22, $f23
    bc1tl L0018E6F8
    sw v1, 0x17C(sp)
    sub.s $f24, $f24, $f21
    addiu a0, sp, 0x90
    addiu a1, sp, 0x200
    jal func_0016F6D0
    mov.s $f12, $f21
    addiu a0, sp, 0x1C0
    jal func_001F92E0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0018E72C
    sw v0, 0x9C(sp)
    sw v1, 0x17C(sp)
L0018E6F8:
    daddu v0, zero, zero
    sw v1, 0x16C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    b L0018E77C
    sw v1, 0x22C(sp)
L0018E72C:
    sw v0, 0x17C(sp)
    sw v0, 0x16C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
L0018E740:
    mtc1 zero, $f0
    nop
    c.le.s $f24, $f0
    bc1fl L0018E55C
    addiu a0, sp, 0x1B0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
L0018E77C:
    ld ra, 0x80(sp)
L0018E780:
    lwc1 $f25, 0x14(sp)
    lq s5, 0x70(sp)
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
    addiu sp, sp, 0x250
}
#pragma schedule on

