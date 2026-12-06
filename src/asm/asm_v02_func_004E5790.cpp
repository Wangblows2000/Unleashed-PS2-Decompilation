/* ASM FALLBACK: C attempts did not reproduce the original */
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
extern "C" void func_00517E30(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00518650(void);
extern "C" void func_005186D0(void);
extern "C" void func_005188A0(void);
extern "C" void func_0051D960(void);
extern "C" void func_0051E430(void);
extern "C" void func_00520C30(void);
extern "C" void func_005239A0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004E5790(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_000D94E0
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_00520C30
    addiu a0, sp, 0x140
    addiu a0, sp, 0x140
    addiu a2, zero, 0x3FFF
    jal func_00518650
    daddu a1, a0, zero
    jal func_000D9530
    addiu a0, s3, 0x33C
    lw v0, -0x4EF0(gp)
    bnel v0, zero, L004E5834
    lw a0, -0x4EF0(gp)
    lb v0, -0x5324(gp)
    bnel v0, zero, L004E582C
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
L004E582C:
    sw v0, -0x4EF0(gp)
    lw a0, -0x4EF0(gp)
L004E5834:
    jal func_00222AB0
    nop
    beql v0, zero, L004E5858
    lwc1 $f21, -0x7B88(gp)
    lui v0, 0xC0A0
    lwc1 $f21, -0x7B84(gp)
    mtc1 v0, $f20
    b L004E5868
    lwc1 $f22, -0x7B80(gp)
L004E5858:
    lui v1, 0x4040
    lui v0, 0xC150
    mtc1 v1, $f22
    mtc1 v0, $f20
L004E5868:
    jal func_000D9350
    nop
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    sw v0, 0xBC(sp)
    addiu a2, sp, 0xB0
    lui v0, 0x3F80
    sw zero, 0xB4(sp)
    sw v0, 0xB0(sp)
    jal func_001FA620
    sw zero, 0xB8(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0xB0
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0xB8(sp)
    sw v0, 0x9C(sp)
    lwc1 $f13, 0xB0(sp)
    jal func_0067B4B8
    sw v0, 0xAC(sp)
    lwc1 $f1, -0x7C50(gp)
    addiu a0, sp, 0x140
    daddu a1, a0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_005186D0
    negu a2, v0
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x80
    addiu a2, s3, 0x360
    swc1 $f22, 0x170(sp)
    addiu a1, v0, 0xD0
    swc1 $f21, 0x174(sp)
    jal func_000ED2F0
    swc1 $f20, 0x178(sp)
    addiu a0, sp, 0x190
    jal func_001F97A0
    addiu a1, sp, 0x80
    ld v1, 0x190(sp)
    lui v0, 0x85
    lwc1 $f0, 0x198(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x70
    sd v1, 0x1B0(sp)
    addiu a1, s3, 0x298
    sw v0, 0x7C(sp)
    jal func_00517E30
    swc1 $f0, 0x1B8(sp)
    addiu a2, s3, 0x360
    addiu a0, sp, 0x60
    jal func_000ED2F0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x180
    jal func_001F97A0
    addiu a1, sp, 0x60
    ld v1, 0x180(sp)
    lui v0, 0x85
    lwc1 $f1, 0x188(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f2, 0x1B0(sp)
    sw v0, 0x6C(sp)
    sd v1, 0x1A0(sp)
    lwc1 $f0, 0x1B8(sp)
    swc1 $f1, 0x1A8(sp)
    sw v0, 0x7C(sp)
    lwc1 $f3, 0x1A0(sp)
    daddu a0, s2, zero
    lwc1 $f1, 0x1A8(sp)
    daddu a1, s2, zero
    mtc1 zero, $f13
    sub.s $f12, $f3, $f2
    jal func_005188A0
    sub.s $f14, $f1, $f0
    lwc1 $f13, 0xB0(sp)
    jal func_0067B4B8
    lwc1 $f12, 0xB8(sp)
    lwc1 $f1, -0x7C50(gp)
    daddu a0, s2, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    jal func_005186D0
    daddu a1, s2, zero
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
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    ld ra, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

