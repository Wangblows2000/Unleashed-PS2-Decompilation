/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D9350(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_00222930(void);
extern "C" void func_00222AB0(void);
extern "C" void func_00517E30(void);
extern "C" void func_00518750(void);
extern "C" void func_005188A0(void);
extern "C" void func_00525EF0(void);
extern "C" void func_00526050(void);
extern "C" void func_005265A0(void);
extern "C" void func_005267A0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004E5A70(void) {
    addiu sp, sp, -0x1E0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x4EF0(gp)
    bnez v0, L004E5ADC
    daddu s0, a1, zero
    lb v0, -0x5324(gp)
    bnel v0, zero, L004E5AD8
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
L004E5AD8:
    sw v0, -0x4EF0(gp)
L004E5ADC:
    jal func_00222AB0
    lw a0, -0x4EF0(gp)
    beql v0, zero, L004E5AFC
    lwc1 $f12, -0x7B7C(gp)
    lui v0, 0x42CD
    mtc1 v0, $f12
    b L004E5B04
    lwc1 $f13, -0x7B78(gp)
L004E5AFC:
    lui v0, 0xC234
    mtc1 v0, $f13
L004E5B04:
    mtc1 zero, $f14
    daddu a0, s0, zero
    jal func_005188A0
    daddu a1, s0, zero
    jal func_000D9350
    nop
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x140
    sw v0, 0x13C(sp)
    addiu a2, sp, 0x130
    lui v0, 0x3F80
    sw zero, 0x134(sp)
    sw v0, 0x130(sp)
    jal func_001FA620
    sw zero, 0x138(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x138(sp)
    sw v0, 0x9C(sp)
    lwc1 $f13, 0x130(sp)
    jal func_0067B4B8
    sw v0, 0xAC(sp)
    lwc1 $f1, -0x7C50(gp)
    daddu a0, s0, zero
    daddu a1, s0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_00518750
    negu a2, v0
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x80
    addiu a2, s1, 0x360
    jal func_000ED2F0
    addiu a1, v0, 0xD0
    addiu a0, sp, 0x1A0
    jal func_001F97A0
    addiu a1, sp, 0x80
    ld v1, 0x1A0(sp)
    lui v0, 0x85
    lwc1 $f0, 0x1A8(sp)
    addiu v0, v0, -0x5D40
    daddu a0, s0, zero
    sw v0, 0x8C(sp)
    sd v1, 0x1D0(sp)
    jal func_00525EF0
    swc1 $f0, 0x1D8(sp)
    addiu a0, zero, 0x2
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00526050
    daddu a3, zero, zero
    lwc1 $f2, 0x1D0(sp)
    daddu s0, zero, zero
    lwc1 $f3, -0x7B54(gp)
    lwc1 $f1, 0x1D8(sp)
    lwc1 $f0, -0x7EFC(gp)
    sub.s $f23, $f3, $f2
    add.s $f22, $f3, $f1
    sub.s $f21, $f0, $f2
    b L004E5CFC
    add.s $f20, $f0, $f1
L004E5C20:
    lui v1, 0x85
    addu v0, v0, s0
    addiu v1, v1, -0x5D40
    sll v0, v0, 2
    sw v1, 0x7C(sp)
    addu v0, s1, v0
    addiu a0, sp, 0x70
    jal func_00517E30
    addiu a1, v0, 0x1D8
    addiu a0, sp, 0x60
    addiu a1, sp, 0x70
    jal func_000ED2F0
    addiu a2, s1, 0x360
    addiu a0, sp, 0x190
    jal func_001F97A0
    addiu a1, sp, 0x60
    ld v1, 0x190(sp)
    lui v0, 0x85
    lwc1 $f0, 0x198(sp)
    addiu v0, v0, -0x5D40
    lui a2, 0x76
    sw v0, 0x6C(sp)
    sd v1, 0x1C0(sp)
    addiu a2, a2, 0x7CE0
    sw v0, 0x7C(sp)
    addiu a1, sp, 0xF0
    addiu a0, zero, 0x8
    swc1 $f0, 0x1C8(sp)
L004E5C90:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004E5C90
    addiu a1, a1, 0x8
    lwc1 $f0, 0x1C0(sp)
    addiu a0, zero, 0x1
    lwc1 $f2, 0x1C8(sp)
    addiu a1, sp, 0xF0
    addiu a2, zero, 0x4
    add.s $f1, $f23, $f0
    add.s $f0, $f21, $f0
    swc1 $f1, 0xF0(sp)
    swc1 $f1, 0x110(sp)
    sub.s $f1, $f22, $f2
    swc1 $f0, 0x100(sp)
    swc1 $f0, 0x120(sp)
    sub.s $f0, $f20, $f2
    swc1 $f1, 0xF4(sp)
    swc1 $f1, 0x104(sp)
    swc1 $f0, 0x114(sp)
    jal func_005265A0
    swc1 $f0, 0x124(sp)
    addiu s0, s0, 0x1
L004E5CFC:
    lw v0, 0x50(s1)
    slt v0, s0, v0
    bnel v0, zero, L004E5C20
    sll v0, s0, 1
    b L004E5DF0
    daddu s0, zero, zero
L004E5D14:
    lui v1, 0x85
    addu v0, v0, s0
    addiu v1, v1, -0x5D40
    sll v0, v0, 2
    sw v1, 0x5C(sp)
    addu v0, s1, v0
    addiu a0, sp, 0x50
    jal func_00517E30
    addiu a1, v0, 0x58
    addiu a0, sp, 0x40
    addiu a1, sp, 0x50
    jal func_000ED2F0
    addiu a2, s1, 0x360
    addiu a0, sp, 0x180
    jal func_001F97A0
    addiu a1, sp, 0x40
    ld v1, 0x180(sp)
    lui v0, 0x85
    lwc1 $f0, 0x188(sp)
    addiu v0, v0, -0x5D40
    lui a2, 0x76
    sw v0, 0x4C(sp)
    sd v1, 0x1B0(sp)
    addiu a2, a2, 0x7D20
    sw v0, 0x5C(sp)
    addiu a1, sp, 0xB0
    addiu a0, zero, 0x8
    swc1 $f0, 0x1B8(sp)
L004E5D84:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004E5D84
    addiu a1, a1, 0x8
    lwc1 $f0, 0x1B0(sp)
    addiu a0, zero, 0x1
    lwc1 $f2, 0x1B8(sp)
    addiu a1, sp, 0xB0
    addiu a2, zero, 0x4
    add.s $f1, $f23, $f0
    add.s $f0, $f21, $f0
    swc1 $f1, 0xB0(sp)
    swc1 $f1, 0xD0(sp)
    sub.s $f1, $f22, $f2
    swc1 $f0, 0xC0(sp)
    swc1 $f0, 0xE0(sp)
    sub.s $f0, $f20, $f2
    swc1 $f1, 0xB4(sp)
    swc1 $f1, 0xC4(sp)
    swc1 $f0, 0xD4(sp)
    jal func_005265A0
    swc1 $f0, 0xE4(sp)
    addiu s0, s0, 0x1
L004E5DF0:
    lw v0, 0x4C(s1)
    slt v0, s0, v0
    bnel v0, zero, L004E5D14
    sll v0, s0, 1
    jal func_005267A0
    nop
    sw zero, 0x50(s1)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw zero, 0x4C(s1)
    sw v1, 0x13C(sp)
    ld ra, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x10(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

