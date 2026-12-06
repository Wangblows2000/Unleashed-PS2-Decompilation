/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000E9D30(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00162200(void);
extern "C" void CStateMachineBase_CStateBase_Construct(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170090(void);
extern "C" void func_001701F0(void);
extern "C" void func_00170A40(void);
extern "C" void func_00172120(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E60(void);
extern "C" void func_00183250(void);
extern "C" void func_001835B0(void);
extern "C" void func_00183F10(void);
extern "C" void func_001847F0(void);
extern "C" void func_00184820(void);
extern "C" void CPlayerSpeedContext_Request2DPath(void);
extern "C" void func_001856C0(void);
extern "C" void func_00187980(void);
extern "C" void func_00187B60(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9760(void);
extern "C" void func_002382E0(void);
extern "C" void func_00238340(void);
extern "C" void func_00238390(void);
extern "C" void func_002383A0(void);
extern "C" void func_00238420(void);
extern "C" void func_00238430(void);
extern "C" void func_00238480(void);
extern "C" void func_002384D0(void);
extern "C" void func_002384E0(void);
extern "C" void func_002385B0(void);
extern "C" void func_00238B30(void);
extern "C" void func_00238B40(void);
extern "C" void func_00238C50(void);
extern "C" void func_00238D70(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_002626F0(void) {
    addiu sp, sp, -0x430
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x418
    jal func_001847F0
    daddu a1, s1, zero
    addiu a0, sp, 0x410
    jal func_00184820
    daddu a1, s1, zero
    addiu a0, sp, 0x3E0
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0x3D0
    jal func_00183250
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x3C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x38C(sp)
    lw a0, 0x418(sp)
    addiu a1, sp, 0x3A0
    addiu a2, sp, 0x390
    jal func_002383A0
    addiu a3, sp, 0x380
    addiu a0, sp, 0x3D0
    jal func_001F9300
    addiu a1, sp, 0x390
    mov.s $f12, $f0
    addiu a0, sp, 0x250
    jal func_0016F6E0
    addiu a1, sp, 0x390
    addiu a0, sp, 0x240
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3D0
    sw v0, 0x24C(sp)
    addiu a2, sp, 0x3B0
    jal func_000ED2F0
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x220
    addiu a1, sp, 0x3C0
    jal func_000DB420
    addiu a2, sp, 0x230
    lui v0, 0x85
    lw a1, 0x418(sp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x370
    sw v0, 0x22C(sp)
    addiu a2, sp, 0x3C0
    sw v0, 0x23C(sp)
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    jal func_00238C50
    sw v0, 0x3AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x36C(sp)
    jal func_00238420
    lw a0, 0x418(sp)
    lw a0, 0x418(sp)
    mov.s $f20, $f0
    jal func_00238480
    addiu a1, sp, 0x360
    lw s0, 0x418(sp)
    jal func_0017F480
    daddu a0, s1, zero
    lwc1 $f1, 0x370(sp)
    daddu a0, s0, zero
    jal func_002382E0
    mul.s $f12, $f1, $f0
    jal func_00238420
    lw a0, 0x418(sp)
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    jal func_001F94C0
    sw v0, 0x35C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x34C(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1t L002628F8
    daddu s0, zero, zero
    jal func_00238390
    lw a0, 0x418(sp)
    c.lt.s $f21, $f0
    bc1tl L002629EC
    lw a0, 0x418(sp)
L002628F8:
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x33C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x320
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x31C(sp)
    lw a0, 0x418(sp)
    mov.s $f12, $f21
    addiu a1, sp, 0x330
    addiu a2, sp, 0x320
    jal func_002384E0
    addiu a3, sp, 0x310
    lwc1 $f12, 0x370(sp)
    addiu a0, sp, 0x210
    jal func_0016F6D0
    addiu a1, sp, 0x310
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x200
    jal func_0016F6D0
    addiu a1, sp, 0x210
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x3E0
    jal func_000ED300
    addiu a2, sp, 0x200
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x350
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lwc1 $f0, 0x364(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1D0
    sw v0, 0x1EC(sp)
    addiu a1, sp, 0x360
    sw v0, 0x1FC(sp)
    swc1 $f0, 0x354(sp)
    addiu a2, sp, 0x3E0
    sw v0, 0x20C(sp)
    jal func_000DB420
    sw v0, 0x21C(sp)
    lwc1 $f0, 0x354(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddiu s0, zero, 0x1
    sw v0, 0x1DC(sp)
    sw v0, 0x31C(sp)
    swc1 $f0, 0x364(sp)
    sw v0, 0x32C(sp)
    b L002629F4
    sw v0, 0x33C(sp)
L002629EC:
    jal func_00238480
    addiu a1, sp, 0x350
L002629F4:
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x350
    jal func_000ED2F0
    addiu a2, sp, 0x360
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x340
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    lbu v0, 0xD0(s2)
    bnel v0, zero, L00262D38
    lbu v0, 0xD0(s2)
    sw v1, 0x30C(sp)
    jal func_001F94C0
    addiu a0, sp, 0x300
    lw s3, 0x410(sp)
    jal func_0017F480
    daddu a0, s1, zero
    lwc1 $f1, 0x370(sp)
    lui v0, 0x4000
    mtc1 v0, $f21
    daddu a0, s3, zero
    jal func_00238420
    mul.s $f22, $f1, $f0
    mtc1 zero, $f1
    daddu a0, s3, zero
    adda.s $f1, $f0
    addiu a1, sp, 0x300
    jal func_00238340
    madd.s $f12, $f21, $f22
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x350
    jal func_000ED2F0
    addiu a2, sp, 0x360
    addiu a0, sp, 0x2F0
    jal func_001F93C0
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    jal func_001835B0
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x300
    jal func_001F9300
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu a1, sp, 0x42C
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x428
    sw v0, 0x19C(sp)
    mov.s $f21, $f0
    lw a0, 0x114(s1)
    jal func_00167510
    addiu a3, zero, 0x1
    beql v0, zero, L00262AF4
    lwc1 $f12, -0x4E7C(gp)
    jal func_00167660
    lw a0, 0x42C(sp)
    lwc1 $f1, 0x428(sp)
    mul.s $f12, $f1, $f0
L00262AF4:
    jal func_0067AFC8
    nop
    c.lt.s $f21, $f0
    bc1f L00262D24
    nop
    addiu a0, sp, 0x2F0
    jal func_001F9300
    addiu a1, sp, 0x3D0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L00262D24
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x70
    beqz v0, L00262B6C
    daddu s4, v0, zero
    jal CStateMachineBase_CStateBase_Construct
    daddu a0, s4, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, 0x1950
    addiu v1, v1, 0x1860
    sw v0, 0x0(s4)
    addiu a0, s4, 0x60
    lui v0, 0x85
    sw v1, 0x0(s4)
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6C(s4)
L00262B6C:
    addiu a0, zero, 0x20
    sw s4, 0x408(sp)
    addiu s3, sp, 0x408
    jal func_000D6BD0
    sw zero, 0x40C(sp)
    beql v0, zero, L00262BB4
    sw v0, 0x40C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, 0x1910
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s4, 0x18(v0)
    sw v0, 0x40C(sp)
L00262BB4:
    bnel v0, zero, L00262BFC
    addiu a0, s3, 0x4
    beqz s4, L00262BD8
    nop
    lw t9, 0x0(s4)
    daddu a0, s4, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00262BD8:
    lui v0, 0x85
    addiu a0, sp, 0x424
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x424(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x424(sp)
    addiu a0, s3, 0x4
L00262BFC:
    daddu a1, s4, zero
    jal func_000E9D30
    daddu a2, s4, zero
    lw v1, 0x408(sp)
    lw v0, 0x40C(sp)
    sw v1, 0x400(sp)
    beqz v0, L00262C2C
    sw v0, 0x404(sp)
    lw v1, 0x404(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00262C2C:
    mtc1 zero, $f12
    addiu a0, sp, 0x3F8
    addiu a1, s2, 0x60
    jal func_00162200
    addiu a2, sp, 0x400
    lw s3, 0x3FC(sp)
    beql s3, zero, L00262C90
    lw s3, 0x404(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00262C8C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00262C8C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00262C8C:
    lw s3, 0x404(sp)
L00262C90:
    beql s3, zero, L00262CDC
    lw s3, 0x40C(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00262CD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00262CD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00262CD8:
    lw s3, 0x40C(sp)
L00262CDC:
    beqz s3, L00262D24
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00262D24
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00262D24
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00262D24:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2FC(sp)
    sw v0, 0x30C(sp)
    lbu v0, 0xD0(s2)
L00262D38:
    beql v0, zero, L00262E54
    lw a0, 0x418(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xC0
    jal func_001F9760
    sw v0, 0x2EC(sp)
    lwc1 $f12, 0x370(sp)
    addiu a0, sp, 0x180
    jal func_0016F6D0
    addiu a1, sp, 0x2E0
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, sp, 0x180
    addiu a0, sp, 0x160
    addiu a1, sp, 0x3E0
    jal func_000ED300
    addiu a2, sp, 0x170
    addiu a0, sp, 0x150
    addiu a1, sp, 0x350
    jal func_000DB420
    addiu a2, sp, 0x160
    lwc1 $f0, 0x364(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x140
    sw v0, 0x15C(sp)
    addiu a1, sp, 0x360
    sw v0, 0x16C(sp)
    swc1 $f0, 0x354(sp)
    addiu a2, sp, 0x3E0
    sw v0, 0x17C(sp)
    jal func_000DB420
    sw v0, 0x18C(sp)
    lwc1 $f0, 0x354(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    sw v0, 0x14C(sp)
    addiu a1, sp, 0x350
    addiu a2, sp, 0x360
    jal func_000ED2F0
    swc1 $f0, 0x364(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x340
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3D0
    sw v0, 0x12C(sp)
    jal func_001F9300
    sw v0, 0x13C(sp)
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L00262E44
    nop
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x340
L00262E44:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00262E5C
    sw v0, 0x2EC(sp)
L00262E54:
    jal func_00238430
    addiu a1, s2, 0xC0
L00262E5C:
    jal func_0017F480
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x340
    mtc1 v0, $f1
    nop
    div.s $f12, $f1, $f0
    nop
    nop
    jal func_001F94D0
    nop
    lwc1 $f0, 0x374(sp)
    lui v0, 0x85
    lw a1, 0x418(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    addiu a0, sp, 0x100
    addiu a2, sp, 0x110
    sw zero, 0x110(sp)
    swc1 $f0, 0x114(sp)
    jal func_00238D70
    sw zero, 0x118(sp)
    addiu a0, sp, 0x340
    jal func_001F92E0
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3B0
    sw v0, 0x10C(sp)
    jal func_001F92E0
    sw v0, 0x11C(sp)
    jal func_00182E60
    daddu a0, s1, zero
    jal func_00182E50
    daddu a0, s1, zero
    addiu a0, sp, 0x2D0
    jal func_001835B0
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x29C(sp)
    lw a0, 0x410(sp)
    addiu a1, sp, 0x2A0
    addiu a2, sp, 0x2C0
    jal func_002383A0
    addiu a3, sp, 0x2B0
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x2C0
    jal func_001F9310
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3E0
    sw v0, 0xEC(sp)
    addiu a2, sp, 0x2A0
    jal func_000ED2F0
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x280
    jal func_001F9300
    addiu a1, sp, 0x290
    lwc1 $f1, -0x7D3C(gp)
    lui v0, 0x3F80
    mov.s $f21, $f0
    mtc1 v0, $f22
    mul.s $f0, $f1, $f0
    abs.s $f0, $f0
    c.lt.s $f22, $f0
    bc1fl L00262FCC
    mov.s $f22, $f0
L00262FCC:
    addiu a0, sp, 0xD0
    jal func_0016FF70
    addiu a1, sp, 0x290
    addiu a0, sp, 0x270
    addiu a1, sp, 0xD0
    jal func_0016F6D0
    mov.s $f12, $f21
    abs.s $f21, $f21
    lui v0, 0x85
    c.lt.s $f21, $f22
    addiu v0, v0, -0x5D40
    bc1f L00263008
    sw v0, 0xDC(sp)
    b L00263010
    addiu a0, sp, 0xC0
L00263008:
    mov.s $f21, $f22
    addiu a0, sp, 0xC0
L00263010:
    jal func_001F93C0
    addiu a1, sp, 0x270
    mov.s $f12, $f21
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    jal func_0017F480
    sw v0, 0xCC(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x90
    jal func_0016F6F0
    addiu a1, sp, 0x270
    addiu a0, sp, 0x340
    jal func_001F92E0
    addiu a1, sp, 0x90
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0x27C(sp)
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    jal func_0017F480
    sw v0, 0x2CC(sp)
    mov.s $f12, $f0
    daddu a0, s2, zero
    jal func_00172120
    addiu a1, sp, 0x340
    addiu a0, sp, 0x80
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0x70
    addiu a1, sp, 0x3E0
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x7C(sp)
    jal func_001835B0
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x3B0
    jal func_001F9300
    addiu a1, sp, 0x260
    lw a0, 0x418(sp)
    jal func_00238420
    abs.s $f21, $f0
    sub.s $f0, $f20, $f0
    abs.s $f12, $f0
    c.le.s $f12, $f21
    bc1tl L00263110
    mov.s $f12, $f21
L00263110:
    lw a0, 0x418(sp)
    addiu a1, sp, 0x3E0
    jal func_002385B0
    daddu a2, zero, zero
    lw s3, 0x410(sp)
    jal func_00238B30
    lw a0, 0x418(sp)
    daddu a0, s3, zero
    daddu a1, v0, zero
    jal func_00238B40
    addiu a2, sp, 0x3E0
    lw a0, 0x410(sp)
    jal func_002384D0
    mov.s $f12, $f0
    jal func_00187B60
    daddu a0, s1, zero
    jal func_00187980
    daddu a0, s1, zero
    jal func_00170090
    daddu a0, s2, zero
    jal func_00183F10
    daddu a0, s1, zero
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f20, $f0
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x12
    sltu v0, zero, v0
    daddu a0, s2, zero
    mov.s $f12, $f20
    jal func_001701F0
    xori a1, v0, 0x1
    beql s0, zero, L002631B0
    lw s0, 0x414(sp)
    lui v0, 0x41A0
    mtc1 v0, $f12
    jal CPlayerSpeedContext_Request2DPath
    daddu a0, s1, zero
    lw s0, 0x414(sp)
L002631B0:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x34C(sp)
    sw v1, 0x35C(sp)
    sw v1, 0x36C(sp)
    sw v1, 0x37C(sp)
    sw v1, 0x3BC(sp)
    sw v1, 0x3CC(sp)
    sw v1, 0x3DC(sp)
    beqz s0, L00263224
    sw v1, 0x3EC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00263224
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00263224
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00263224:
    lw s0, 0x41C(sp)
    beql s0, zero, L00263274
    ld ra, 0x60(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00263270
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00263270
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00263270:
    ld ra, 0x60(sp)
L00263274:
    lwc1 $f22, 0x8(sp)
    lq s4, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x430
}
#pragma schedule on

