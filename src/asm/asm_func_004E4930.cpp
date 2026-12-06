/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D9350(void);
extern "C" void func_000D94E0(void);
extern "C" void func_000D9530(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_00222930(void);
extern "C" void func_00222AB0(void);
extern "C" void func_003D7D90(void);
extern "C" void func_00517FD0(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00518650(void);
extern "C" void func_005186D0(void);
extern "C" void func_005188A0(void);
extern "C" void func_0051D960(void);
extern "C" void func_0051E430(void);
extern "C" void func_00520C30(void);
extern "C" void func_005239A0(void);
extern "C" void func_00525660(void);
extern "C" void func_00525EF0(void);
extern "C" void func_00525FE0(void);
extern "C" void func_00526050(void);
extern "C" void func_005265A0(void);
extern "C" void func_005267A0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004E4930(void) {
    addiu sp, sp, -0x420
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    jal func_000D94E0
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    lui v0, 0x76
    lwc1 $f1, 0x7C40(v0)
    lui v0, 0x76
    lwc1 $f2, 0x7C44(v0)
    swc1 $f1, 0x360(sp)
    lui v0, 0x76
    lwc1 $f0, 0x7C48(v0)
    swc1 $f2, 0x364(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7C4C(v0)
    swc1 $f0, 0x368(sp)
    lui v0, 0x76
    lwc1 $f0, 0x7C50(v0)
    swc1 $f1, 0x36C(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7C54(v0)
    swc1 $f0, 0x410(sp)
    lui v0, 0x76
    lwc1 $f0, 0x7C58(v0)
    swc1 $f1, 0x414(sp)
    lw v0, -0x4EF0(gp)
    bnez v0, L004E49F8
    swc1 $f0, 0x418(sp)
    lb v0, -0x5324(gp)
    bnel v0, zero, L004E49F4
    addiu v0, gp, -0x5320
    jal func_00222930
    addiu a0, gp, -0x5320
    lui a1, 0x22
    lui a2, 0x8A
    addiu a0, gp, -0x5320
    addiu a1, a1, 0x2940
    jal func_00539F80
    addiu a2, a2, -0x7720
    addiu v0, zero, 0x1
    sb v0, -0x5324(gp)
    addiu v0, gp, -0x5320
L004E49F4:
    sw v0, -0x4EF0(gp)
L004E49F8:
    jal func_00222AB0
    lw a0, -0x4EF0(gp)
    beql v0, zero, L004E4A1C
    lwc1 $f12, -0x7B7C(gp)
    lui v0, 0x42CD
    mtc1 v0, $f12
    mtc1 zero, $f2
    b L004E4A28
    lwc1 $f11, -0x7B78(gp)
L004E4A1C:
    lui v0, 0xC234
    mtc1 v0, $f11
    mtc1 zero, $f2
L004E4A28:
    addiu v1, sp, 0x320
    beqz v1, L004E4A50
    addiu v0, zero, 0x40
L004E4A34:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4A34
    nop
L004E4A50:
    lui v0, 0xC228
    lui a1, 0x4228
    mtc1 v0, $f0
    lui a0, 0xBF80
    add.s $f8, $f0, $f12
    addiu v1, sp, 0x2E0
    addiu v0, zero, 0x40
    mtc1 a0, $f0
    nop
    add.s $f9, $f0, $f2
    lwc1 $f0, -0x7B74(gp)
    mtc1 a1, $f1
    nop
    add.s $f10, $f1, $f11
    add.s $f7, $f1, $f12
    add.s $f0, $f0, $f11
    swc1 $f8, 0x320(sp)
    swc1 $f8, 0x340(sp)
    swc1 $f9, 0x328(sp)
    swc1 $f9, 0x338(sp)
    swc1 $f9, 0x348(sp)
    swc1 $f9, 0x358(sp)
    swc1 $f10, 0x324(sp)
    swc1 $f10, 0x334(sp)
    swc1 $f7, 0x330(sp)
    swc1 $f7, 0x350(sp)
    swc1 $f0, 0x344(sp)
    beqz v1, L004E4AE0
    swc1 $f0, 0x354(sp)
L004E4AC4:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4AC4
    nop
L004E4AE0:
    lui v0, 0xC228
    addiu v1, sp, 0x2A0
    mtc1 v0, $f0
    nop
    add.s $f6, $f0, $f11
    addiu v0, zero, 0x40
    lwc1 $f0, -0x7B70(gp)
    swc1 $f8, 0x2E0(sp)
    swc1 $f9, 0x2E8(sp)
    add.s $f0, $f0, $f11
    swc1 $f7, 0x2F0(sp)
    swc1 $f9, 0x2F8(sp)
    swc1 $f8, 0x300(sp)
    swc1 $f9, 0x308(sp)
    swc1 $f6, 0x2E4(sp)
    swc1 $f6, 0x2F4(sp)
    swc1 $f7, 0x310(sp)
    swc1 $f9, 0x318(sp)
    swc1 $f0, 0x304(sp)
    beqz v1, L004E4B50
    swc1 $f0, 0x314(sp)
L004E4B34:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4B34
    nop
L004E4B50:
    lwc1 $f2, -0x7B70(gp)
    addiu v1, sp, 0x260
    lwc1 $f1, -0x7B6C(gp)
    addiu v0, zero, 0x40
    lwc1 $f0, -0x7B68(gp)
    add.s $f3, $f2, $f12
    add.s $f2, $f0, $f12
    lwc1 $f0, -0x7B64(gp)
    add.s $f5, $f1, $f11
    add.s $f4, $f0, $f11
    swc1 $f10, 0x2A4(sp)
    swc1 $f9, 0x2A8(sp)
    swc1 $f12, 0x2B0(sp)
    swc1 $f9, 0x2B8(sp)
    swc1 $f8, 0x2C0(sp)
    swc1 $f11, 0x2C4(sp)
    swc1 $f9, 0x2C8(sp)
    swc1 $f3, 0x2A0(sp)
    swc1 $f9, 0x2D8(sp)
    swc1 $f5, 0x2B4(sp)
    swc1 $f2, 0x2D0(sp)
    beqz v1, L004E4BC8
    swc1 $f4, 0x2D4(sp)
L004E4BAC:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4BAC
    nop
L004E4BC8:
    addiu v1, sp, 0x220
    addiu v0, zero, 0x40
    swc1 $f8, 0x260(sp)
    swc1 $f10, 0x264(sp)
    swc1 $f9, 0x268(sp)
    swc1 $f3, 0x270(sp)
    swc1 $f10, 0x274(sp)
    swc1 $f9, 0x278(sp)
    swc1 $f8, 0x280(sp)
    swc1 $f6, 0x284(sp)
    swc1 $f9, 0x288(sp)
    swc1 $f3, 0x290(sp)
    swc1 $f6, 0x294(sp)
    beqz v1, L004E4C20
    swc1 $f9, 0x298(sp)
L004E4C04:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4C04
    nop
L004E4C20:
    lwc1 $f1, -0x7B60(gp)
    addiu v1, sp, 0x1E0
    lwc1 $f0, -0x7B5C(gp)
    addiu v0, zero, 0x40
    swc1 $f3, 0x220(sp)
    swc1 $f2, 0x250(sp)
    add.s $f3, $f1, $f11
    add.s $f2, $f0, $f11
    swc1 $f8, 0x240(sp)
    swc1 $f6, 0x224(sp)
    swc1 $f9, 0x228(sp)
    swc1 $f12, 0x230(sp)
    swc1 $f9, 0x238(sp)
    swc1 $f3, 0x234(sp)
    swc1 $f11, 0x244(sp)
    swc1 $f9, 0x248(sp)
    swc1 $f9, 0x258(sp)
    beqz v1, L004E4C88
    swc1 $f2, 0x254(sp)
L004E4C6C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4C6C
    nop
L004E4C88:
    lwc1 $f1, -0x7B74(gp)
    addiu v1, sp, 0x1A0
    lwc1 $f0, -0x7B58(gp)
    addiu v0, zero, 0x40
    swc1 $f5, 0x1F4(sp)
    add.s $f1, $f1, $f12
    add.s $f0, $f0, $f12
    swc1 $f4, 0x214(sp)
    swc1 $f10, 0x1E4(sp)
    swc1 $f9, 0x1E8(sp)
    swc1 $f12, 0x1F0(sp)
    swc1 $f9, 0x1F8(sp)
    swc1 $f7, 0x200(sp)
    swc1 $f1, 0x1E0(sp)
    swc1 $f11, 0x204(sp)
    swc1 $f9, 0x208(sp)
    swc1 $f9, 0x218(sp)
    beqz v1, L004E4CF0
    swc1 $f0, 0x210(sp)
L004E4CD4:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4CD4
    nop
L004E4CF0:
    addiu v1, sp, 0x160
    addiu v0, zero, 0x40
    swc1 $f7, 0x1A0(sp)
    swc1 $f10, 0x1A4(sp)
    swc1 $f10, 0x1B4(sp)
    swc1 $f9, 0x1A8(sp)
    swc1 $f1, 0x1B0(sp)
    swc1 $f9, 0x1B8(sp)
    swc1 $f7, 0x1C0(sp)
    swc1 $f6, 0x1C4(sp)
    swc1 $f9, 0x1C8(sp)
    swc1 $f1, 0x1D0(sp)
    swc1 $f6, 0x1D4(sp)
    beqz v1, L004E4D48
    swc1 $f9, 0x1D8(sp)
L004E4D2C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E4D2C
    nop
L004E4D48:
    lui a2, 0x76
    addiu a1, sp, 0x120
    swc1 $f1, 0x160(sp)
    addiu a2, a2, 0x7C60
    swc1 $f6, 0x164(sp)
    addiu a0, zero, 0x8
    swc1 $f12, 0x170(sp)
    swc1 $f3, 0x174(sp)
    swc1 $f7, 0x180(sp)
    swc1 $f11, 0x184(sp)
    swc1 $f0, 0x190(sp)
    swc1 $f2, 0x194(sp)
    swc1 $f9, 0x168(sp)
    swc1 $f9, 0x178(sp)
    swc1 $f9, 0x188(sp)
    swc1 $f9, 0x198(sp)
L004E4D88:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004E4D88
    addiu a1, a1, 0x8
    lw v0, -0x4EF0(gp)
    bnel v0, zero, L004E4DF4
    lw a0, -0x4EF0(gp)
    lb v0, -0x5324(gp)
    bnel v0, zero, L004E4DEC
    addiu v0, gp, -0x5320
    jal func_00222930
    addiu a0, gp, -0x5320
    lui a1, 0x22
    lui a2, 0x8A
    addiu a0, gp, -0x5320
    addiu a1, a1, 0x2940
    jal func_00539F80
    addiu a2, a2, -0x7720
    addiu v0, zero, 0x1
    sb v0, -0x5324(gp)
    addiu v0, gp, -0x5320
L004E4DEC:
    sw v0, -0x4EF0(gp)
    lw a0, -0x4EF0(gp)
L004E4DF4:
    jal func_00222AB0
    nop
    beqz v0, L004E4E10
    nop
    lui v0, 0x42A0
    sw v0, 0x130(sp)
    sw v0, 0x150(sp)
L004E4E10:
    lui a2, 0x76
    addiu a1, sp, 0xE0
    addiu a2, a2, 0x7CA0
    addiu a0, zero, 0x8
L004E4E20:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004E4E20
    addiu a1, a1, 0x8
    jal func_00525EF0
    daddu a0, s2, zero
    lui v0, 0x3F00
    addiu a0, sp, 0x360
    mtc1 v0, $f12
    jal func_00525FE0
    addiu a1, sp, 0x410
    jal func_00525660
    addiu a0, zero, 0x1
    addiu a1, zero, 0x1
    addiu a0, zero, 0x2
    daddu a2, a1, zero
    jal func_00526050
    daddu a3, zero, zero
    addiu a0, zero, 0x1
    addiu a1, sp, 0x320
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x2E0
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x2A0
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x260
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x220
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x1E0
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x1A0
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x160
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0x120
    jal func_005265A0
    addiu a2, zero, 0x4
    addiu a0, zero, 0x1
    addiu a1, sp, 0xE0
    jal func_005265A0
    addiu a2, zero, 0x4
    jal func_005267A0
    nop
    jal func_000D9530
    addiu a0, s3, 0x324
    jal func_00520C30
    addiu a0, sp, 0x3B0
    addiu a0, sp, 0x3B0
    addiu a2, zero, 0x3FFF
    jal func_00518650
    daddu a1, a0, zero
    jal func_000D9350
    nop
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA0
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x90
    lui v0, 0x3F80
    sw zero, 0x94(sp)
    sw v0, 0x90(sp)
    jal func_001FA620
    sw zero, 0x98(sp)
    addiu a0, sp, 0x70
    addiu a1, sp, 0x90
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x98(sp)
    sw v0, 0x7C(sp)
    lwc1 $f13, 0x90(sp)
    jal func_0067B4B8
    sw v0, 0x8C(sp)
    lwc1 $f1, -0x7C50(gp)
    addiu a0, sp, 0x3B0
    daddu a1, a0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_005186D0
    negu a2, v0
    lui v0, 0x88
    addiu v1, zero, 0x30
    lw v0, -0x850(v0)
    bnel v0, v1, L004E5008
    lw v0, -0x4EF0(gp)
    lui v0, 0x88
    addiu v1, zero, 0x2
    lw v0, -0x844(v0)
    bne v0, v1, L004E5004
    nop
    daddu a0, s2, zero
    daddu a1, s2, zero
    jal func_005186D0
    addiu a2, zero, 0x3FFF
L004E5004:
    lw v0, -0x4EF0(gp)
L004E5008:
    bnel v0, zero, L004E5050
    lw a0, -0x4EF0(gp)
    lb v0, -0x5324(gp)
    bnel v0, zero, L004E5048
    addiu v0, gp, -0x5320
    jal func_00222930
    addiu a0, gp, -0x5320
    lui a1, 0x22
    lui a2, 0x8A
    addiu a0, gp, -0x5320
    addiu a1, a1, 0x2940
    jal func_00539F80
    addiu a2, a2, -0x7720
    addiu v0, zero, 0x1
    sb v0, -0x5324(gp)
    addiu v0, gp, -0x5320
L004E5048:
    sw v0, -0x4EF0(gp)
    lw a0, -0x4EF0(gp)
L004E5050:
    jal func_00222AB0
    nop
    beql v0, zero, L004E5078
    lwc1 $f1, -0x7B88(gp)
    lui v0, 0xC0A0
    lwc1 $f1, -0x7B84(gp)
    lwc1 $f20, -0x7DA8(gp)
    mtc1 v0, $f0
    b L004E508C
    lwc1 $f2, -0x7B80(gp)
L004E5078:
    lui v1, 0x4040
    lui v0, 0xC150
    lwc1 $f20, -0x7B90(gp)
    mtc1 v1, $f2
    mtc1 v0, $f0
L004E508C:
    swc1 $f2, 0x3E0(sp)
    daddu a0, s2, zero
    swc1 $f1, 0x3E4(sp)
    daddu a1, s2, zero
    swc1 $f0, 0x3E8(sp)
    lwc1 $f1, 0x370(s3)
    lwc1 $f0, 0x378(s3)
    mtc1 zero, $f13
    neg.s $f12, $f1
    jal func_005188A0
    neg.s $f14, $f0
    lw v0, -0x5028(gp)
    addiu a2, s3, 0x360
    addiu a0, sp, 0x60
    jal func_000ED2F0
    addiu a1, v0, 0xD0
    addiu a0, sp, 0x3F0
    jal func_001F97A0
    addiu a1, sp, 0x60
    ld v1, 0x3F0(sp)
    lui v0, 0x85
    lwc1 $f0, 0x3F8(sp)
    addiu a0, sp, 0x400
    addiu v0, v0, -0x5D40
    daddu a1, a0, zero
    sd v1, 0x400(sp)
    mov.s $f12, $f20
    sw v0, 0x6C(sp)
    jal func_00517FD0
    swc1 $f0, 0x408(sp)
    lwc1 $f1, 0x408(sp)
    lui v0, 0x4040
    mtc1 v0, $f0
    addiu a0, sp, 0x3B0
    lwc1 $f2, 0x400(sp)
    daddu a1, a0, zero
    sub.s $f0, $f1, $f0
    mtc1 zero, $f13
    neg.s $f12, $f2
    jal func_005188A0
    neg.s $f14, $f0
    daddu a2, s2, zero
    addiu a0, sp, 0x370
    jal Matrix4_Multiply
    addiu a1, sp, 0x3B0
    lw s2, 0x14(s1)
    jal func_003D7D90
    daddu a0, s1, zero
    daddu a0, s2, zero
    daddu a1, v0, zero
    jal func_0051E430
    daddu a2, zero, zero
    lw a0, 0x10(s1)
    daddu t1, s0, zero
    lw a1, 0x14(s1)
    addiu t0, sp, 0x370
    lw a2, 0x4(s1)
    lw a3, 0x18(s1)
    jal func_0051D960
    addiu t2, zero, 0x1
    lw a0, 0x4(s1)
    lui a3, 0x8000
    lw a1, 0x10(s1)
    lw a2, 0x14(s1)
    jal func_005239A0
    daddu t0, zero, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x420
}
#pragma schedule on

