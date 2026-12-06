/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D9350(void);
extern "C" void func_000D94E0(void);
extern "C" void func_000D9530(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_00222930(void);
extern "C" void func_00222AB0(void);
extern "C" void func_003D7D90(void);
extern "C" void func_00517E30(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00518650(void);
extern "C" void func_005186D0(void);
extern "C" void func_0051D960(void);
extern "C" void func_0051E430(void);
extern "C" void func_00520C30(void);
extern "C" void func_005239A0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004E51C0(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    daddu s1, a2, zero
    jal func_000D94E0
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    jal func_00520C30
    addiu a0, sp, 0x140
    addiu a0, sp, 0x140
    addiu a2, zero, 0x3FFF
    jal func_00518650
    daddu a1, a0, zero
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x90
    jal func_001F9D00
    addiu a1, v0, 0x40
    addiu a0, sp, 0x190
    jal func_001F97A0
    addiu a1, sp, 0x90
    ld v1, 0x190(sp)
    lui v0, 0x85
    lwc1 $f0, 0x198(sp)
    addiu v0, v0, -0x5D40
    mtc1 zero, $f1
    sd v1, 0x1B0(sp)
    swc1 $f0, 0x1B8(sp)
    lwc1 $f0, 0x1B0(sp)
    c.eq.s $f1, $f0
    bc1f L004E526C
    sw v0, 0x9C(sp)
    lwc1 $f0, 0x1B4(sp)
    c.eq.s $f1, $f0
    bc1fl L004E5270
    lw v0, -0x5028(gp)
    lwc1 $f0, 0x1B8(sp)
    c.eq.s $f1, $f0
    bc1tl L004E53B4
    lw v0, -0x4EF0(gp)
L004E526C:
    lw v0, -0x5028(gp)
L004E5270:
    addiu a0, sp, 0x180
    jal func_001F97A0
    addiu a1, v0, 0xD0
    ld v1, 0x180(sp)
    lui v0, 0x85
    lwc1 $f0, 0x188(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x80
    sd v1, 0x1A0(sp)
    addiu a1, sp, 0x1B0
    jal func_00517E30
    swc1 $f0, 0x1A8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    jal func_00517E30
    sw v0, 0x7C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x80
    jal func_000ED2F0
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0xF0(sp)
    sw v0, 0x7C(sp)
    lwc1 $f13, 0xF8(sp)
    jal func_0067B4B8
    sw v0, 0x8C(sp)
    lwc1 $f1, -0x7C50(gp)
    addiu a0, sp, 0x140
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    jal func_005186D0
    daddu a1, a0, zero
    addiu a0, sp, 0x140
    addiu a2, zero, 0x7FFF
    jal func_005186D0
    daddu a1, a0, zero
    jal func_000D9350
    nop
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xB0
    sw v0, 0xAC(sp)
    addiu a2, sp, 0xA0
    lui v0, 0x3F80
    sw zero, 0xA4(sp)
    sw v0, 0xA0(sp)
    jal func_001FA620
    sw zero, 0xA8(sp)
    addiu a0, sp, 0x50
    addiu a1, sp, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0xA8(sp)
    sw v0, 0x5C(sp)
    lwc1 $f13, 0xA0(sp)
    jal func_0067B4B8
    sw v0, 0x6C(sp)
    lwc1 $f1, -0x7C50(gp)
    addiu a0, sp, 0x140
    daddu a1, a0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_005186D0
    negu a2, v0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xFC(sp)
    lw v0, -0x4EF0(gp)
L004E53B4:
    bnel v0, zero, L004E53FC
    lw a0, -0x4EF0(gp)
    lb v0, -0x5324(gp)
    bnel v0, zero, L004E53F4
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
L004E53F4:
    sw v0, -0x4EF0(gp)
    lw a0, -0x4EF0(gp)
L004E53FC:
    jal func_00222AB0
    nop
    beql v0, zero, L004E5420
    lwc1 $f1, -0x7B88(gp)
    lui v0, 0xC0A0
    lwc1 $f1, -0x7B84(gp)
    mtc1 v0, $f0
    b L004E5430
    lwc1 $f2, -0x7B80(gp)
L004E5420:
    lui v1, 0x4040
    lui v0, 0xC150
    mtc1 v1, $f2
    mtc1 v0, $f0
L004E5430:
    swc1 $f2, 0x170(sp)
    addiu a0, s3, 0x324
    swc1 $f1, 0x174(sp)
    jal func_000D9530
    swc1 $f0, 0x178(sp)
    daddu a2, s2, zero
    addiu a0, sp, 0x100
    jal Matrix4_Multiply
    addiu a1, sp, 0x140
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
    addiu t0, sp, 0x100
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
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

