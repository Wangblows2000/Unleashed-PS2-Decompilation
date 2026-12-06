/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001DA790(void);
extern "C" void func_001DA7A0(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_001EF1E0(void);
extern "C" void func_001EF220(void);
extern "C" void func_001EF2A0(void);
extern "C" void func_001EF2D0(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8AC0(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9A70(void);
extern "C" void func_00201CB0(void);
extern "C" void func_00201EA0(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_002119F0(void);
extern "C" void func_00211A00(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E80(void);
extern "C" void func_0024A130(void);
extern "C" void func_0024E9D0(void);
extern "C" void func_003ECB90(void);
extern "C" void func_003ED370(void);
extern "C" void func_003ED490(void);
extern "C" void func_003ED920(void);
extern "C" void func_003EDC10(void);
extern "C" void func_003EDCF0(void);
#pragma schedule off
extern "C" asm void func_00249740(void) {
    addiu sp, sp, -0x3B0
    lui v0, 0x85
    sd ra, 0x20(sp)
    addiu v0, v0, -0x5D40
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0x3A0
    mov.s $f20, $f12
    jal func_001F94C0
    sw v0, 0x3AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x39C(sp)
    jal func_001EF220
    daddu a0, s0, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x240
    jal func_000DB420
    addiu a1, sp, 0x3A0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    jal func_001EF2D0
    sw v0, 0x24C(sp)
    lwc1 $f0, 0x0(v0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x370
    addiu a1, s0, 0x440
    swc1 $f0, 0x380(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x384(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x388(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x38C(sp)
    jal func_001F9760
    sw v1, 0x37C(sp)
    lbu v0, 0x37C(s0)
    beql v0, zero, L00249958
    lbu v1, 0x385(s0)
    lwc1 $f1, 0x1484(s0)
    lwc1 $f0, -0x7B38(gp)
    c.le.s $f1, $f0
    bc1t L00249878
    nop
    lui a1, 0x88
    addiu a0, sp, 0x230
    addiu a1, a1, 0xF90
    jal func_001F8BE0
    addiu a2, s0, 0x1480
    lwc1 $f0, 0x238(sp)
    addiu a0, sp, 0x1F0
    lwc1 $f2, 0x230(sp)
    addiu a1, sp, 0x360
    lwc1 $f1, 0x234(sp)
    swc1 $f0, 0x368(sp)
    lwc1 $f0, 0x23C(sp)
    swc1 $f2, 0x360(sp)
    swc1 $f1, 0x364(sp)
    jal func_001F8A30
    swc1 $f0, 0x36C(sp)
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x1F0
    jal func_001DA790
    addiu a2, s0, 0x440
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x370
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
L00249878:
    lui v0, 0x88
    addiu v1, zero, 0x42
    lw v0, -0x850(v0)
    bne v0, v1, L00249954
    nop
    lw v1, 0x2778(s0)
    addiu v0, zero, 0x1
    sltu v1, zero, v1
    xori v1, v1, 0x1
    andi v1, v1, 0xFF
    bne v1, v0, L00249954
    nop
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x1490
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x1C0
    lui v0, 0xBF80
    sw zero, 0x1C0(sp)
    sw v0, 0x1C4(sp)
    jal func_001DA7A0
    sw zero, 0x1C8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x350
    sw v0, 0x1CC(sp)
    jal func_001DA7A0
    addiu a2, s0, 0x1490
    lwc1 $f1, 0x344(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0024991C
    lwc1 $f0, 0x3E0(s0)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x340
    lwc1 $f0, 0x3E0(s0)
L0024991C:
    lui v0, 0x4248
    mtc1 v0, $f1
    addiu a0, sp, 0x330
    addiu a1, sp, 0x340
    jal func_0016F6D0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x370
    jal func_001F92E0
    addiu a1, sp, 0x330
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    sw v0, 0x35C(sp)
L00249954:
    lbu v1, 0x385(s0)
L00249958:
    addiu v0, zero, 0x1
    bnel v1, v0, L00249A08
    addiu a0, s0, 0x1DF0
    lbu v0, 0x37C(s0)
    beql v0, zero, L002499F8
    addiu a0, sp, 0x370
    addiu a0, s0, 0x1480
    jal func_001F96E0
    addiu a1, s0, 0x1DF0
    lui v0, 0x85
    addiu a0, sp, 0x320
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    jal func_001F94C0
    sw v0, 0x32C(sp)
    mtc1 zero, $f0
    nop
    c.lt.s $f21, $f0
    bc1fl L002499D4
    lwc1 $f1, 0x138C(s0)
    mov.s $f12, $f21
    addiu a0, sp, 0x1B0
    jal func_0016F6D0
    addiu a1, s0, 0x1480
    addiu a0, s0, 0x1DF0
    jal func_001F92E0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1BC(sp)
    lwc1 $f1, 0x138C(s0)
L002499D4:
    lui v0, 0x3F80
    mtc1 v0, $f0
    addiu a0, s0, 0x1DF0
    jal func_001F94D0
    sub.s $f12, $f0, $f1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x32C(sp)
    addiu a0, sp, 0x370
L002499F8:
    jal func_001F92E0
    addiu a1, s0, 0x1DF0
    sb zero, 0x385(s0)
    addiu a0, s0, 0x1DF0
L00249A08:
    jal func_001F94C0
    nop
    addiu a0, sp, 0x370
    jal func_001F92E0
    addiu a1, s0, 0x1DE0
    lbu a3, 0x37F(s0)
    addiu a0, s0, 0x2EF0
    addiu a1, sp, 0x3A0
    jal func_003ECB90
    addiu a2, sp, 0x370
    addiu a0, s0, 0x2F00
    addiu a1, sp, 0x3A0
    addiu a2, sp, 0x370
    jal func_003ECB90
    daddu a3, zero, zero
    lw v1, 0x33E4(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L00249AC0
    sw zero, 0x33F0(s0)
    lbu v0, 0x37F(s0)
    bnez v0, L00249ABC
    nop
    lwc1 $f1, 0x3E0(s0)
    lwc1 $f0, 0x33F0(s0)
    mtc1 zero, $f2
    add.s $f0, $f0, $f1
    swc1 $f0, 0x33F0(s0)
    lwc1 $f4, 0x378(sp)
    lwc1 $f3, 0x33EC(s0)
    lwc1 $f5, 0x33E8(s0)
    lwc1 $f0, 0x370(sp)
    mula.s $f4, $f3
    madd.s $f1, $f0, $f5
    c.le.s $f1, $f2
    bc1fl L00249AC4
    lw v1, 0x33FC(s0)
    adda.s $f2, $f0
    lwc1 $f0, -0x7DEC(gp)
    mul.s $f1, $f1, $f0
    msub.s $f0, $f1, $f5
    adda.s $f2, $f4
    swc1 $f0, 0x370(sp)
    msub.s $f0, $f1, $f3
    b L00249AC0
    swc1 $f0, 0x378(sp)
L00249ABC:
    sw zero, 0x33F0(s0)
L00249AC0:
    lw v1, 0x33FC(s0)
L00249AC4:
    addiu v0, zero, 0x1
    bnel v1, v0, L00249B64
    sw zero, 0x33FC(s0)
    lbu v0, 0x37C(s0)
    bnez v0, L00249B60
    nop
    lwc1 $f4, 0x3404(s0)
    lwc1 $f1, 0x378(sp)
    lwc1 $f2, 0x370(sp)
    lwc1 $f3, 0x3400(s0)
    mula.s $f1, $f4
    mtc1 zero, $f0
    madd.s $f1, $f2, $f3
    c.lt.s $f1, $f0
    bc1fl L00249B68
    addiu a0, s0, 0x3500
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    swc1 $f3, 0x310(sp)
    sw v0, 0x31C(sp)
    swc1 $f0, 0x314(sp)
    jal Vec3_Normalize
    swc1 $f4, 0x318(sp)
    addiu a0, sp, 0x310
    jal func_001F96E0
    addiu a1, sp, 0x370
    mov.s $f12, $f0
    addiu a0, sp, 0x1A0
    jal func_0016F6E0
    addiu a1, sp, 0x310
    addiu a0, sp, 0x370
    jal func_001F92F0
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    b L00249B64
    sw v0, 0x31C(sp)
L00249B60:
    sw zero, 0x33FC(s0)
L00249B64:
    addiu a0, s0, 0x3500
L00249B68:
    daddu a1, s0, zero
    jal func_003ED920
    addiu a2, sp, 0x370
    addiu a0, s0, 0x3520
    jal func_003EDCF0
    addiu a1, sp, 0x370
    lw a0, 0x55C(s0)
    jal func_00212DD0
    addiu a1, sp, 0x3A0
    lw a0, 0x55C(s0)
    jal func_002119A0
    addiu a1, sp, 0x370
    lbu v0, 0x38D(s0)
    bnel v0, zero, L00249DE0
    addiu a0, sp, 0x120
    jal func_001EC4E0
    mov.s $f12, $f20
    lw a0, 0x55C(s0)
    jal func_0020F470
    mov.s $f12, $f0
    lw a1, 0x55C(s0)
    jal func_00212E20
    addiu a0, sp, 0x190
    addiu a0, sp, 0x180
    addiu a1, sp, 0x390
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, s0, 0x33E4
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    lw a1, 0x55C(s0)
    jal func_003ED490
    addiu a2, s0, 0x1DE0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x160
    sw v1, 0x2EC(sp)
    addiu a1, sp, 0x170
    sw v0, 0x2E4(sp)
    sw v0, 0x174(sp)
    sw v1, 0x2FC(sp)
    sw v1, 0x17C(sp)
    sb zero, 0x2D0(sp)
    sw zero, 0x2E0(sp)
    sw zero, 0x2E8(sp)
    sw zero, 0x2F0(sp)
    sw zero, 0x2F4(sp)
    sw zero, 0x2F8(sp)
    sw zero, 0x170(sp)
    jal func_0016FF70
    sw zero, 0x178(sp)
    lw a0, 0x55C(s0)
    lwc1 $f12, -0x75BC(gp)
    addiu a1, sp, 0x2D0
    addiu a2, sp, 0x160
    jal func_00211A00
    addiu a3, zero, 0x1
    lbu v0, 0x2D0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    beqz v0, L00249DB8
    sw v1, 0x17C(sp)
    lbu v0, 0x37C(s0)
    bnel v0, zero, L00249D98
    addiu a0, sp, 0x130
    addiu a0, sp, 0x2C0
    jal func_001F93C0
    addiu a1, sp, 0x370
    addiu a0, sp, 0x2E0
    jal func_001F96E0
    addiu a1, sp, 0x2C0
    lwc1 $f1, -0x7B30(gp)
    c.lt.s $f0, $f1
    bc1f L00249D88
    nop
    lwc1 $f1, 0x2E4(sp)
    lwc1 $f0, -0x7BD8(gp)
    c.le.s $f1, $f0
    bc1t L00249D88
    nop
    addiu a0, s0, 0x440
    addiu a1, sp, 0x370
    jal func_001F9A70
    addiu a2, sp, 0x2E0
    lbu v1, 0x390(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L00249D4C
    lwc1 $f12, -0x7C9C(gp)
    lwc1 $f12, -0x7C9C(gp)
    jal func_001F94D0
    addiu a0, s0, 0x440
    addiu a0, s0, 0x440
    jal func_001F96E0
    addiu a1, sp, 0x2E0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L00249D0C
    nop
    sb zero, 0x390(s0)
L00249D0C:
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x440
    jal func_001F9760
    sw v0, 0x15C(sp)
    addiu a0, s0, 0xA50
    jal func_0024A130
    addiu a1, sp, 0x150
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sb v0, 0x37C(s0)
    b L00249D60
    sw zero, 0x3C0(s0)
L00249D4C:
    jal func_001F94D0
    addiu a0, s0, 0x440
    addiu v0, zero, 0x1
    sb v0, 0x37C(s0)
    sw zero, 0x3C0(s0)
L00249D60:
    lwc1 $f12, -0x75BC(gp)
    addiu a0, sp, 0x140
    jal func_0016F6D0
    addiu a1, s0, 0x440
    addiu a0, sp, 0x390
    jal func_001F92E0
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
L00249D88:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2CC(sp)
    addiu a0, sp, 0x130
L00249D98:
    addiu a1, s0, 0x1480
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    b L00249DCC
    sw zero, 0x14B0(s0)
L00249DB8:
    sb zero, 0x37C(s0)
    lui v0, 0x3F80
    sw zero, 0x1480(s0)
    sw v0, 0x1484(s0)
    sw zero, 0x1488(s0)
L00249DCC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2FC(sp)
    b L00249E00
    sw v0, 0x2EC(sp)
L00249DE0:
    addiu a1, sp, 0x390
    jal func_000DB420
    addiu a2, sp, 0x3A0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x12C(sp)
    sb v0, 0x37C(s0)
L00249E00:
    jal func_00212E80
    lw a0, 0x55C(s0)
    lw v0, 0x4(v0)
    sb v0, 0x39C(s0)
    jal func_00212E80
    lw a0, 0x55C(s0)
    lb a1, 0x39C(s0)
    daddu a2, v0, zero
    jal func_003EDC10
    addiu a0, s0, 0x3520
    addiu a0, s0, 0x2A90
    jal func_003ED370
    addiu a1, sp, 0x390
    beql v0, zero, L00249E48
    sw zero, 0x14B4(s0)
    addiu v0, zero, 0x1
    sb v0, 0x37C(s0)
    sw zero, 0x14B4(s0)
L00249E48:
    lw v0, 0x568(s0)
    beql v0, zero, L00249FC8
    lw a2, 0x3CC(s0)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x390
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x110
    lui v0, 0x3F00
    sw zero, 0x110(sp)
    sw v0, 0x114(sp)
    jal func_000ED300
    sw zero, 0x118(sp)
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x390
    sw v0, 0x10C(sp)
    addiu a2, sp, 0x100
    lui v0, 0xC1A0
    sw zero, 0x100(sp)
    sw v0, 0x104(sp)
    jal func_000ED300
    sw zero, 0x108(sp)
    lw a0, 0x568(s0)
    addiu a1, sp, 0x270
    lw t0, -0x4FC4(gp)
    addiu a2, sp, 0x2A0
    jal func_00201EA0
    addiu a3, sp, 0xF0
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    beqz v1, L00249F94
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xE0
    addiu a1, s0, 0x14A0
    jal func_000DB420
    addiu a2, sp, 0x280
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f3, 0x278(sp)
    sw v0, 0xEC(sp)
    lwc1 $f2, 0x274(sp)
    lwc1 $f1, 0x270(sp)
    mtc1 zero, $f0
    nop
    swc1 $f1, 0x1490(s0)
    swc1 $f2, 0x1494(s0)
    swc1 $f3, 0x1498(s0)
    lwc1 $f2, 0x14A4(s0)
    lwc1 $f1, 0x394(sp)
    sub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00249F74
    swc1 $f1, 0x14B0(s0)
    swc1 $f0, 0x14B0(s0)
L00249F74:
    lw a0, 0x290(sp)
    beql a0, zero, L00249FA0
    lbu v0, 0x37C(s0)
    lw a1, 0x2768(s0)
    jal func_00201CB0
    addiu a2, s0, 0x14B4
    b L00249F9C
    nop
L00249F94:
    lui v0, 0x41A0
    sw v0, 0x14B0(s0)
L00249F9C:
    lbu v0, 0x37C(s0)
L00249FA0:
    beqz v0, L00249FAC
    nop
    sw zero, 0x14B0(s0)
L00249FAC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    sw v0, 0x27C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    lw a2, 0x3CC(s0)
L00249FC8:
    lui a1, 0x88
    addiu a0, sp, 0x260
    jal func_001F8AC0
    addiu a1, a1, 0xF90
    lui a1, 0x88
    addiu a0, sp, 0x250
    addiu a1, a1, 0xF90
    jal func_001F8BE0
    addiu a2, s0, 0x470
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x250
    jal func_001F8840
    addiu a2, sp, 0x260
    lwc1 $f0, 0xD8(sp)
    daddu a0, s0, zero
    lwc1 $f2, 0xD0(sp)
    addiu a1, sp, 0x390
    lwc1 $f1, 0xD4(sp)
    swc1 $f0, 0x388(sp)
    lwc1 $f0, 0xDC(sp)
    swc1 $f2, 0x380(sp)
    swc1 $f1, 0x384(sp)
    jal func_001EF1E0
    swc1 $f0, 0x38C(sp)
    daddu a0, s0, zero
    jal func_001EF2A0
    addiu a1, sp, 0x380
    lbu v0, 0x37C(s0)
    beql v0, zero, L0024A070
    addiu a0, sp, 0x70
    lw a1, 0x55C(s0)
    jal func_002119F0
    addiu a0, sp, 0xC0
    addiu a0, sp, 0xB0
    addiu a1, s0, 0x440
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x70
L0024A070:
    jal func_001F8A30
    addiu a1, sp, 0x380
    lui a2, 0x88
    addiu a0, sp, 0x60
    addiu a1, sp, 0x70
    jal func_001DA790
    addiu a2, a2, 0xF30
    addiu a0, sp, 0x50
    addiu a1, s0, 0x460
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x390
    sw v0, 0x5C(sp)
    addiu a2, sp, 0x3A0
    jal func_000ED2F0
    sw v0, 0x6C(sp)
    addiu a0, sp, 0x30
    addiu a1, s0, 0x450
    jal func_000DB420
    addiu a2, sp, 0x40
    lui v1, 0x85
    lui v0, 0x41F0
    addiu v1, v1, -0x5D40
    addiu a0, s0, 0x450
    mtc1 v0, $f12
    sw v1, 0x3C(sp)
    jal func_001F94D0
    sw v1, 0x4C(sp)
    jal func_0024E9D0
    daddu a0, s0, zero
    bnez v0, L0024A100
    nop
    sb zero, 0x394(s0)
L0024A100:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x37C(sp)
    sw v1, 0x39C(sp)
    sw v1, 0x3AC(sp)
    ld ra, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x3B0
}
#pragma schedule on

