/* ASM FALLBACK: no C attempt: ~1000-instruction branchy function with dozens of vector temporaries, one-shot C judged infeasible */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016DFC0(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016E840(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_001733F0(void);
extern "C" void func_00173A10(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_001834F0(void);
extern "C" void func_001835F0(void);
extern "C" void func_00183720(void);
extern "C" void func_001841A0(void);
extern "C" void func_001841B0(void);
extern "C" void func_00184210(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_001859B0(void);
extern "C" void func_001866B0(void);
extern "C" void func_001866C0(void);
extern "C" void func_001873A0(void);
extern "C" void func_00187430(void);
extern "C" void func_00189010(void);
extern "C" void func_00190210(void);
extern "C" void func_001E4840(void);
extern "C" void func_001E4C80(void);
extern "C" void func_001E4CE0(void);
extern "C" void func_001EF500(void);
extern "C" void func_001F8740(void);
extern "C" void func_001F8830(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8A70(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA590(void);
extern "C" void func_002D62C0(void);
extern "C" void func_002D6320(void);
extern "C" void func_003BE040(void);
extern "C" void func_003BE210(void);
extern "C" void func_003BE3A0(void);
extern "C" void func_003BE4A0(void);
extern "C" void func_003BE6F0(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_003BD010(void) {
    addiu sp, sp, -0x5E0
    sd ra, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    daddu s4, a0, zero
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s3, v0, zero
    lui a1, 0x80
    daddu a0, s3, zero
    jal func_0016DFC0
    daddiu s2, zero, 0x1
    andi s1, v0, 0xFF
    jal func_00182E50
    daddu a0, s3, zero
    sltu v0, zero, v0
    daddu a0, s3, zero
    xori v0, v0, 0x1
    addiu a1, zero, 0x3B
    jal func_001856C0
    andi s0, v0, 0xFF
    andi s5, v0, 0xFF
    addiu a0, sp, 0x560
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x56C(sp)
    daddu a0, s4, zero
    jal func_001699C0
    addiu a1, sp, 0x560
    daddu a0, s3, zero
    jal func_001E4840
    addiu a1, sp, 0x560
    beqz s0, L003BD0F4
    nop
    addiu a0, sp, 0x360
    jal func_00189010
    daddu a1, s3, zero
    addiu a0, sp, 0x350
    jal func_0016FF70
    addiu a1, sp, 0x360
    daddu a0, s3, zero
    jal func_001835F0
    addiu a1, sp, 0x350
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
L003BD0F4:
    beql s0, zero, L003BD13C
    addiu a0, sp, 0x560
    daddu s2, zero, zero
    bnez s5, L003BD138
    daddu s1, zero, zero
    lui a2, 0x7C
    addiu a0, sp, 0x340
    addiu a1, sp, 0x560
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    daddu a0, s3, zero
    sw v0, 0x34C(sp)
    jal func_0016E840
    addiu a1, a1, 0x2DD0
L003BD138:
    addiu a0, sp, 0x560
L003BD13C:
    jal func_001F93A0
    nop
    mov.s $f25, $f0
    addiu a0, sp, 0x550
    jal func_001F93C0
    addiu a1, sp, 0x560
    jal func_001866C0
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x540
    jal func_0016F6D0
    addiu a1, sp, 0x560
    lwc1 $f0, -0x7EC0(gp)
    c.lt.s $f25, $f0
    bc1t L003BD3C4
    lwc1 $f20, -0x7E20(gp)
    beql s1, zero, L003BD2D0
    addiu a0, sp, 0x2F0
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x560
    jal func_001F9760
    sw v0, 0x33C(sp)
    lwc1 $f12, -0x7D0C(gp)
    daddu a0, s4, zero
    jal func_003BE3A0
    addiu a1, sp, 0x330
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L003BD2CC
    sw v0, 0x33C(sp)
    addiu a0, sp, 0x320
    jal func_001F93C0
    addiu a1, sp, 0x560
    lw a0, 0x114(s3)
    addiu a1, sp, 0x5DC
    addiu a2, sp, 0x5D8
    jal func_00167510
    addiu a3, zero, 0x77
    beql v0, zero, L003BD1F8
    lwc1 $f1, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5DC(sp)
    lwc1 $f1, 0x5D8(sp)
    mul.s $f1, $f1, $f0
L003BD1F8:
    lwc1 $f0, -0x7E84(gp)
    addiu a0, sp, 0x310
    daddu a1, s4, zero
    addiu a2, sp, 0x320
    jal func_003BE210
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x300
    addiu a1, sp, 0x550
    jal func_000DB420
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu a1, sp, 0x5D4
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x5D0
    sw v0, 0x30C(sp)
    sw v0, 0x31C(sp)
    sw v0, 0x32C(sp)
    lw a0, 0x114(s3)
    jal func_00167510
    addiu a3, zero, 0x79
    beql v0, zero, L003BD260
    lwc1 $f20, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5D4(sp)
    lwc1 $f1, 0x5D0(sp)
    mul.s $f20, $f1, $f0
L003BD260:
    lw t9, 0x0(s3)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s3, zero
    lbu v0, 0x5E(s4)
    bnel v0, zero, L003BD3C8
    lwc1 $f12, -0x623C(gp)
    jal func_001866C0
    daddu a0, s3, zero
    lw a0, 0x114(s3)
    mov.s $f21, $f0
    addiu a1, sp, 0x5CC
    addiu a2, sp, 0x5C8
    jal func_00167510
    addiu a3, zero, 0xC4
    beql v0, zero, L003BD2B4
    lwc1 $f0, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5CC(sp)
    lwc1 $f1, 0x5C8(sp)
    mul.s $f0, $f1, $f0
L003BD2B4:
    mul.s $f12, $f21, $f0
    jal func_001866B0
    daddu a0, s3, zero
    addiu v0, zero, 0x1
    b L003BD3C4
    sb v0, 0x5E(s4)
L003BD2CC:
    addiu a0, sp, 0x2F0
L003BD2D0:
    jal func_001F93C0
    addiu a1, sp, 0x560
    lw a0, 0x114(s3)
    addiu a1, sp, 0x5C4
    addiu a2, sp, 0x5C0
    jal func_00167510
    addiu a3, zero, 0x76
    beql v0, zero, L003BD304
    lwc1 $f1, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5C4(sp)
    lwc1 $f1, 0x5C0(sp)
    mul.s $f1, $f1, $f0
L003BD304:
    lwc1 $f0, -0x7E84(gp)
    addiu a0, sp, 0x2E0
    daddu a1, s4, zero
    addiu a2, sp, 0x2F0
    jal func_003BE040
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x550
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu a1, sp, 0x5BC
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x5B8
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
    sw v0, 0x2FC(sp)
    lw a0, 0x114(s3)
    jal func_00167510
    addiu a3, zero, 0x78
    beql v0, zero, L003BD36C
    lwc1 $f20, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5BC(sp)
    lwc1 $f1, 0x5B8(sp)
    mul.s $f20, $f1, $f0
L003BD36C:
    lw t9, 0x0(s3)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_001866C0
    sb zero, 0x5E(s4)
    lw a0, 0x114(s3)
    mov.s $f21, $f0
    addiu a1, sp, 0x5B4
    addiu a2, sp, 0x5B0
    jal func_00167510
    addiu a3, zero, 0xC3
    beql v0, zero, L003BD3B8
    lwc1 $f0, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5B4(sp)
    lwc1 $f1, 0x5B0(sp)
    mul.s $f0, $f1, $f0
L003BD3B8:
    mul.s $f12, $f21, $f0
    jal func_001866B0
    daddu a0, s3, zero
L003BD3C4:
    lwc1 $f12, -0x623C(gp)
L003BD3C8:
    jal func_00173A10
    daddu a0, s4, zero
    addiu a0, sp, 0x2C0
    jal func_00183720
    daddu a1, s3, zero
    addiu a0, sp, 0x2B0
    jal func_0016E610
    daddu a1, s3, zero
    addiu a0, sp, 0x2C0
    jal func_001F9300
    addiu a1, sp, 0x2B0
    mov.s $f21, $f0
    lui v0, 0x85
    mtc1 zero, $f0
    addiu v0, v0, -0x5D40
    c.le.s $f21, $f0
    sw v0, 0x2BC(sp)
    bc1t L003BD448
    sw v0, 0x2CC(sp)
    jal func_0017F480
    daddu a0, s3, zero
    nop
    nop
    div.s $f1, $f21, $f0
    lui v0, 0x4140
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L003BD440
    mov.s $f1, $f0
L003BD440:
    b L003BD47C
    neg.s $f21, $f1
L003BD448:
    jal func_0017F480
    daddu a0, s3, zero
    neg.s $f1, $f21
    lui v0, 0x4140
    div.s $f21, $f1, $f0
    nop
    mtc1 v0, $f0
    nop
    c.lt.s $f21, $f0
    bc1fl L003BD47C
    mov.s $f21, $f0
    b L003BD47C
    nop
L003BD47C:
    addiu a0, sp, 0x2A0
    jal func_0016E610
    daddu a1, s3, zero
    mov.s $f12, $f21
    addiu a0, sp, 0x530
    jal func_0016F6D0
    addiu a1, sp, 0x2A0
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x2AC(sp)
    jal func_00187430
    addiu a2, sp, 0x530
    addiu a0, sp, 0x280
    addiu a1, sp, 0x530
    jal func_000DB420
    addiu a2, sp, 0x290
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    jal func_0017F480
    sw v0, 0x29C(sp)
    mov.s $f12, $f0
    daddu a0, s3, zero
    jal func_001834F0
    addiu a1, sp, 0x530
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    daddu a0, s3, zero
    sw v0, 0x53C(sp)
    jal func_0016E840
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    addiu a0, sp, 0x520
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x52C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x51C(sp)
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    addiu a1, sp, 0x520
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a2, sp, 0x510
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    daddu a0, s3, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, -0x6240(gp)
    jal func_001873A0
    mul.s $f13, $f1, $f0
    addiu a0, sp, 0x270
    jal func_0016E680
    daddu a1, s3, zero
    addiu a0, sp, 0x500
    jal func_001F93C0
    addiu a1, sp, 0x270
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_00184210
    sw v0, 0x27C(sp)
    lwc1 $f1, 0x70(s4)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x260
    addiu a1, sp, 0x550
    mul.s $f21, $f1, $f0
    jal func_001F9760
    sw v0, 0x26C(sp)
    lui v0, 0x3F80
    daddu a2, s2, zero
    mtc1 v0, $f13
    addiu a0, sp, 0x4F0
    mov.s $f12, $f21
    daddu a1, s4, zero
    addiu a3, sp, 0x260
    jal func_003BE4A0
    mov.s $f14, $f13
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_0017F480
    sw v0, 0x26C(sp)
    mov.s $f12, $f0
    daddu a0, s3, zero
    jal func_001834F0
    addiu a1, sp, 0x4F0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x38
    sw v0, 0x4FC(sp)
    jal func_001856E0
    sw v0, 0x50C(sp)
    daddu a0, s3, zero
    jal func_001856E0
    addiu a1, zero, 0x39
    daddu a0, s3, zero
    jal func_001856E0
    addiu a1, zero, 0x3A
    jal func_001733F0
    daddu a0, s4, zero
    addiu a0, sp, 0x250
    jal func_00190210
    daddu a1, s3, zero
    addiu a0, sp, 0x4E0
    jal func_001F93C0
    addiu a1, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x4D0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_00183720
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x4C0
    jal func_001F93C0
    addiu a1, sp, 0x4D0
    jal func_001F93A0
    addiu a0, sp, 0x4D0
    bnez s0, L003BD810
    mov.s $f24, $f0
    lui v0, 0x85
    addiu a0, sp, 0x490
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4E0
    jal func_001F9760
    sw v0, 0x49C(sp)
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    c.le.s $f24, $f0
    bc1tl L003BD7B8
    addiu a0, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x480
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    sw v0, 0x24C(sp)
    addiu a2, sp, 0x4E0
    lui v0, 0x3F80
    sw zero, 0x240(sp)
    sw v0, 0x248(sp)
    jal func_001F8BE0
    sw zero, 0x244(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x470
    sw v1, 0x24C(sp)
    addiu a1, sp, 0x230
    sw v1, 0x23C(sp)
    addiu a2, sp, 0x4C0
    sw v0, 0x238(sp)
    sw zero, 0x230(sp)
    jal func_001F8BE0
    sw zero, 0x234(sp)
    lui v0, 0x85
    addiu a1, sp, 0x5AC
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x5A8
    sw v0, 0x23C(sp)
    lw a0, 0x114(s3)
    jal func_00167510
    addiu a3, zero, 0x7A
    beql v0, zero, L003BD748
    lwc1 $f12, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5AC(sp)
    lwc1 $f1, 0x5A8(sp)
    mul.s $f12, $f1, $f0
L003BD748:
    addiu a0, sp, 0x460
    addiu a1, sp, 0x480
    jal func_001F8A70
    addiu a2, sp, 0x470
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    sw v0, 0x1EC(sp)
    lui v0, 0x3F80
    sw zero, 0x1E0(sp)
    sw v0, 0x1E8(sp)
    jal func_001F8A30
    sw zero, 0x1E4(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1F0
    jal func_001FA590
    addiu a2, sp, 0x1E0
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x490
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x1B0
L003BD7B8:
    jal func_001F93C0
    addiu a1, sp, 0x490
    daddu a0, s3, zero
    jal func_001859B0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_001841A0
    sw v0, 0x1BC(sp)
    lwc1 $f0, 0x0(v0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f0, 0x4B0(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x4B4(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x4B8(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x4BC(sp)
    b L003BD908
    sw v1, 0x49C(sp)
L003BD810:
    beqz s5, L003BD908
    nop
    lwc1 $f0, -0x7EC0(gp)
    c.le.s $f25, $f0
    bc1t L003BD908
    nop
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    c.lt.s $f24, $f0
    bc1f L003BD908
    nop
    addiu a0, sp, 0x1A0
    jal func_001F93C0
    addiu a1, sp, 0x550
    addiu a0, sp, 0x450
    daddu a1, s4, zero
    jal func_003BE6F0
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    sw zero, 0x454(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x450(sp)
    lwc1 $f13, 0x458(sp)
    jal func_0067B4B8
    sw v0, 0x1AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x440
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    sw v0, 0x19C(sp)
    mov.s $f12, $f0
    lui v0, 0x3F80
    sw zero, 0x190(sp)
    sw v0, 0x194(sp)
    jal func_001F8B20
    sw zero, 0x198(sp)
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_001841A0
    sw v0, 0x19C(sp)
    lwc1 $f0, 0x0(v0)
    addiu a0, sp, 0x420
    lwc1 $f12, -0x7D3C(gp)
    addiu a1, sp, 0x430
    addiu a2, sp, 0x440
    swc1 $f0, 0x430(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x434(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x438(sp)
    lwc1 $f0, 0xC(v0)
    jal func_001F8A70
    swc1 $f0, 0x43C(sp)
    daddu a0, s3, zero
    addiu a1, sp, 0x420
    jal func_001841B0
    addiu a2, zero, 0x1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x45C(sp)
L003BD908:
    bnel s0, zero, L003BDB64
    daddu a0, s3, zero
    lwc1 $f0, -0x7EC0(gp)
    c.le.s $f25, $f0
    bc1tl L003BDA6C
    lui v0, 0x3F00
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f24, $f0
    bc1t L003BDA68
    nop
    addiu a0, sp, 0x180
    jal func_001F93C0
    addiu a1, sp, 0x550
    addiu a0, sp, 0x410
    daddu a1, s4, zero
    jal func_003BE6F0
    addiu a2, sp, 0x180
    lui v0, 0x85
    sw zero, 0x414(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x410(sp)
    lwc1 $f13, 0x418(sp)
    jal func_0067B4B8
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x400
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x170
    sw v0, 0x17C(sp)
    mov.s $f12, $f0
    lui v0, 0x3F80
    sw zero, 0x170(sp)
    sw v0, 0x174(sp)
    jal func_001F8B20
    sw zero, 0x178(sp)
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_001841A0
    sw v0, 0x17C(sp)
    lwc1 $f0, 0x0(v0)
    addiu a0, sp, 0x3E0
    addiu a1, sp, 0x3F0
    addiu a2, s4, 0x60
    swc1 $f0, 0x3F0(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x3F4(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x3F8(sp)
    lwc1 $f0, 0xC(v0)
    jal func_001F8840
    swc1 $f0, 0x3FC(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x160
    addiu a1, sp, 0x3E0
    jal func_001F8A70
    addiu a2, sp, 0x400
    lwc1 $f0, 0x160(sp)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x3F0
    swc1 $f0, 0x60(s4)
    lwc1 $f0, 0x164(sp)
    swc1 $f0, 0x64(s4)
    lwc1 $f0, 0x168(sp)
    swc1 $f0, 0x68(s4)
    lwc1 $f0, 0x16C(sp)
    swc1 $f0, 0x6C(s4)
    lwc1 $f0, 0x60(s4)
    swc1 $f0, 0x4A0(sp)
    lwc1 $f0, 0x64(s4)
    swc1 $f0, 0x4A4(sp)
    lwc1 $f0, 0x68(s4)
    swc1 $f0, 0x4A8(sp)
    lwc1 $f0, 0x6C(s4)
    jal func_001F8740
    swc1 $f0, 0x4AC(sp)
    addiu a0, s4, 0x60
    jal func_001F8830
    addiu a1, sp, 0x150
    lw a0, 0xD0(s3)
    jal func_001EF500
    addiu a1, s4, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L003BDC14
    sw v0, 0x41C(sp)
L003BDA68:
    lui v0, 0x3F00
L003BDA6C:
    mtc1 v0, $f0
    nop
    c.le.s $f24, $f0
    bc1tl L003BDB38
    lw a0, 0xD0(s3)
    jal func_001841A0
    daddu a0, s3, zero
    lwc1 $f0, 0x0(v0)
    addiu a0, sp, 0x3C0
    addiu a1, sp, 0x3D0
    addiu a2, s4, 0x60
    swc1 $f0, 0x3D0(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x3D4(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x3D8(sp)
    lwc1 $f0, 0xC(v0)
    jal func_001F8840
    swc1 $f0, 0x3DC(sp)
    lwc1 $f12, -0x7EA8(gp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x3C0
    jal func_001F8A70
    addiu a2, sp, 0x3D0
    lwc1 $f0, 0x140(sp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x3D0
    swc1 $f0, 0x60(s4)
    lwc1 $f0, 0x144(sp)
    swc1 $f0, 0x64(s4)
    lwc1 $f0, 0x148(sp)
    swc1 $f0, 0x68(s4)
    lwc1 $f0, 0x14C(sp)
    swc1 $f0, 0x6C(s4)
    lwc1 $f0, 0x60(s4)
    swc1 $f0, 0x4A0(sp)
    lwc1 $f0, 0x64(s4)
    swc1 $f0, 0x4A4(sp)
    lwc1 $f0, 0x68(s4)
    swc1 $f0, 0x4A8(sp)
    lwc1 $f0, 0x6C(s4)
    jal func_001F8740
    swc1 $f0, 0x4AC(sp)
    addiu a0, s4, 0x60
    jal func_001F8830
    addiu a1, sp, 0x130
    lw a0, 0xD0(s3)
    jal func_001EF500
    addiu a1, s4, 0x60
    b L003BDC14
    nop
L003BDB38:
    jal func_001EF500
    addiu a1, s4, 0x60
    lwc1 $f0, 0x60(s4)
    swc1 $f0, 0x4A0(sp)
    lwc1 $f0, 0x64(s4)
    swc1 $f0, 0x4A4(sp)
    lwc1 $f0, 0x68(s4)
    swc1 $f0, 0x4A8(sp)
    lwc1 $f0, 0x6C(s4)
    b L003BDC14
    swc1 $f0, 0x4AC(sp)
L003BDB64:
    jal func_001841A0
    nop
    lwc1 $f0, 0x0(v0)
    addiu a0, sp, 0x3A0
    addiu a1, sp, 0x3B0
    addiu a2, s4, 0x60
    swc1 $f0, 0x3B0(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x3B4(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x3B8(sp)
    lwc1 $f0, 0xC(v0)
    jal func_001F8840
    swc1 $f0, 0x3BC(sp)
    lwc1 $f12, -0x7EA8(gp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x3A0
    jal func_001F8A70
    addiu a2, sp, 0x3B0
    lwc1 $f0, 0x120(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x3B0
    swc1 $f0, 0x60(s4)
    lwc1 $f0, 0x124(sp)
    swc1 $f0, 0x64(s4)
    lwc1 $f0, 0x128(sp)
    swc1 $f0, 0x68(s4)
    lwc1 $f0, 0x12C(sp)
    jal func_001F8740
    swc1 $f0, 0x6C(s4)
    addiu a0, s4, 0x60
    jal func_001F8830
    addiu a1, sp, 0x110
    lw a0, 0xD0(s3)
    jal func_001EF500
    addiu a1, s4, 0x60
    lwc1 $f0, 0x60(s4)
    swc1 $f0, 0x4A0(sp)
    lwc1 $f0, 0x64(s4)
    swc1 $f0, 0x4A4(sp)
    lwc1 $f0, 0x68(s4)
    swc1 $f0, 0x4A8(sp)
    lwc1 $f0, 0x6C(s4)
    swc1 $f0, 0x4AC(sp)
L003BDC14:
    bnel s0, zero, L003BDECC
    lui v0, 0x3F80
    lw a0, 0x114(s3)
    addiu a1, sp, 0x5A4
    addiu a2, sp, 0x5A0
    jal func_00167510
    addiu a3, zero, 0xC5
    beql v0, zero, L003BDC48
    lwc1 $f23, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x5A4(sp)
    lwc1 $f1, 0x5A0(sp)
    mul.s $f23, $f1, $f0
L003BDC48:
    lw a0, 0x114(s3)
    addiu a1, sp, 0x59C
    addiu a2, sp, 0x598
    jal func_00167510
    addiu a3, zero, 0xC6
    beql v0, zero, L003BDC74
    lwc1 $f22, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x59C(sp)
    lwc1 $f1, 0x598(sp)
    mul.s $f22, $f1, $f0
L003BDC74:
    lw a0, 0x114(s3)
    addiu a1, sp, 0x594
    addiu a2, sp, 0x590
    jal func_00167510
    addiu a3, zero, 0xC7
    beql v0, zero, L003BDCA0
    lwc1 $f21, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x594(sp)
    lwc1 $f1, 0x590(sp)
    mul.s $f21, $f1, $f0
L003BDCA0:
    lw a0, 0x114(s3)
    addiu a1, sp, 0x58C
    addiu a2, sp, 0x588
    jal func_00167510
    addiu a3, zero, 0xC8
    beql v0, zero, L003BDCCC
    lwc1 $f20, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x58C(sp)
    lwc1 $f1, 0x588(sp)
    mul.s $f20, $f1, $f0
L003BDCCC:
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4B0
    sw v0, 0x39C(sp)
    lui v0, 0x3F80
    sw zero, 0x390(sp)
    sw v0, 0x398(sp)
    jal func_001FA1B0
    sw zero, 0x394(sp)
    addiu a0, sp, 0x380
    addiu a1, sp, 0xD0
    jal func_001FA590
    addiu a2, sp, 0x390
    addiu a0, sp, 0x90
    jal func_001FA1B0
    addiu a1, sp, 0x4A0
    addiu a0, sp, 0x370
    addiu a1, sp, 0x90
    jal func_001FA590
    addiu a2, sp, 0x390
    beql s1, zero, L003BDE04
    lw a0, 0x114(s3)
    lw a0, 0x114(s3)
    addiu a1, sp, 0x584
    addiu a2, sp, 0x580
    jal func_00167510
    addiu a3, zero, 0x77
    beql v0, zero, L003BDD54
    lwc1 $f1, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x584(sp)
    lwc1 $f1, 0x580(sp)
    mul.s $f1, $f1, $f0
L003BDD54:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    mov.s $f22, $f0
    addiu a0, sp, 0x380
    jal func_001F9300
    addiu a1, sp, 0x370
    sub.s $f2, $f0, $f22
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    sub.s $f0, $f1, $f22
    div.s $f0, $f2, $f0
    nop
    nop
    c.lt.s $f1, $f0
    bc1fl L003BDD9C
    mov.s $f1, $f0
L003BDD9C:
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f1
    bc1tl L003BDDB0
    mov.s $f2, $f1
L003BDDB0:
    lui v1, 0x3F80
    lui v0, 0x3F00
    mtc1 v1, $f0
    nop
    sub.s $f2, $f0, $f2
    mtc1 v0, $f0
    nop
    c.lt.s $f2, $f0
    mtc1 zero, $f0
    sub.s $f1, $f20, $f21
    adda.s $f0, $f21
    bc1t L003BDDF4
    madd.s $f20, $f2, $f1
    jal func_001E4C80
    daddu a0, s3, zero
    b L003BDEB0
    nop
L003BDDF4:
    jal func_001E4CE0
    daddu a0, s3, zero
    b L003BDEB0
    nop
L003BDE04:
    addiu a1, sp, 0x57C
    addiu a2, sp, 0x578
    jal func_00167510
    addiu a3, zero, 0x76
    beql v0, zero, L003BDE2C
    lwc1 $f1, -0x4AB4(gp)
    jal func_00167660
    lw a0, 0x57C(sp)
    lwc1 $f1, 0x578(sp)
    mul.s $f1, $f1, $f0
L003BDE2C:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    mov.s $f20, $f0
    addiu a0, sp, 0x380
    jal func_001F9300
    addiu a1, sp, 0x370
    sub.s $f2, $f0, $f20
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    sub.s $f0, $f1, $f20
    div.s $f0, $f2, $f0
    nop
    nop
    c.lt.s $f1, $f0
    bc1fl L003BDE74
    mov.s $f1, $f0
L003BDE74:
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f1
    bc1tl L003BDE88
    mov.s $f2, $f1
L003BDE88:
    lui v0, 0x3F80
    daddu a0, s3, zero
    mtc1 v0, $f0
    nop
    sub.s $f2, $f0, $f2
    mtc1 zero, $f0
    sub.s $f1, $f22, $f23
    adda.s $f0, $f23
    jal func_001E4CE0
    madd.s $f20, $f2, $f1
L003BDEB0:
    lui v0, 0x85
    swc1 $f20, 0x70(s4)
    addiu v0, v0, -0x5D40
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    b L003BDED0
    sw v0, 0x39C(sp)
L003BDECC:
    sw v0, 0x70(s4)
L003BDED0:
    bnez s0, L003BDF24
    nop
    lwc1 $f0, -0x7EC0(gp)
    c.le.s $f25, $f0
    bc1t L003BDF24
    nop
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f24, $f0
    bc1t L003BDF24
    nop
    beql s1, zero, L003BDF1C
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_001856D0
    addiu a1, zero, 0x39
    b L003BDF24
    nop
L003BDF1C:
    jal func_001856D0
    addiu a1, zero, 0x38
L003BDF24:
    bnel s0, zero, L003BDF5C
    addiu a0, s3, 0x3FC
    lui v0, 0x40A0
    mtc1 v0, $f0
    nop
    c.le.s $f24, $f0
    bc1t L003BDF58
    nop
    addiu a0, s3, 0x3FC
    jal func_002D62C0
    addiu a1, zero, 0xC
    b L003BDF64
    nop
L003BDF58:
    addiu a0, s3, 0x3FC
L003BDF5C:
    jal func_002D6320
    addiu a1, zero, 0xC
L003BDF64:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4CC(sp)
    sw v1, 0x4DC(sp)
    sw v1, 0x4EC(sp)
    sw v1, 0x51C(sp)
    sw v1, 0x52C(sp)
    sw v1, 0x54C(sp)
    sw v1, 0x55C(sp)
    sw v1, 0x56C(sp)
    ld ra, 0x80(sp)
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
    addiu sp, sp, 0x5E0
}
#pragma schedule on

