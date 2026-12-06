/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void CVector_Construct15(void);
extern "C" void func_0025E580(void);
extern "C" void func_0025E5F0(void);
extern "C" void func_0025E7D0(void);
extern "C" void func_0025E800(void);
extern "C" void func_0025EAF0(void);
extern "C" void func_0025EB40(void);
extern "C" void func_00260540(void);
extern "C" void func_00545270(void);
extern "C" void func_005484A0(void);
#pragma schedule off
extern "C" asm void func_002797D0(void) {
    addiu sp, sp, -0x1D0
    lui v0, 0x85
    sd ra, 0xC0(sp)
    addiu v0, v0, -0x5D40
    sq fp, 0xB0(sp)
    sq s7, 0xA0(sp)
    sq s6, 0x90(sp)
    daddu s7, a3, zero
    sq s5, 0x80(sp)
    daddu s6, a2, zero
    sq s4, 0x70(sp)
    daddu s5, a0, zero
    sq s3, 0x60(sp)
    daddu s4, a1, zero
    sq s2, 0x50(sp)
    addiu a0, sp, 0x130
    sq s1, 0x40(sp)
    sq s0, 0x30(sp)
    swc1 $f31, 0x2C(sp)
    swc1 $f30, 0x28(sp)
    swc1 $f29, 0x24(sp)
    swc1 $f28, 0x20(sp)
    swc1 $f27, 0x1C(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw s3, 0x30(a3)
    mtc1 zero, $f31
    jal func_001F94C0
    sw v0, 0x13C(sp)
    lw v1, 0xC(s5)
    bnel v1, zero, L00279BBC
    sw zero, 0xC(s5)
    b L00279B74
    daddu s2, zero, zero
L0027986C:
    addu v0, s4, v0
    lw a1, 0x0(v0)
    jal func_00260540
    daddu a0, s7, zero
    daddu s0, v0, zero
    daddu a0, s3, zero
    daddu a1, s0, zero
    jal func_0025EB40
    addiu a2, zero, 0x1
    bnel v0, zero, L002798AC
    addiu a0, s3, 0x10
    addiu a0, s3, 0x4
    jal func_0025E5F0
    daddu a1, s0, zero
    b L0027993C
    lw v1, 0x8(s5)
L002798AC:
    jal func_0025E5F0
    daddu a1, s0, zero
    lw v1, 0x0(s3)
    daddu s1, v0, zero
    sll a0, s0, 1
    addiu v0, zero, -0x1
    lw v1, 0x4(v1)
    addu v1, v1, a0
    lh a1, 0x0(v1)
    beql a1, v0, L00279908
    addiu a0, s3, 0x4
    jal func_0025EAF0
    daddu a0, s3, zero
    daddu fp, v0, zero
    addiu a0, s3, 0x4
    jal func_0025E5F0
    daddu a1, s0, zero
    daddu a0, v0, zero
    daddu a1, fp, zero
    jal func_0025E800
    daddu a2, s1, zero
    b L00279920
    daddu a0, s3, zero
L00279908:
    jal func_0025E5F0
    daddu a1, s0, zero
    daddu a0, v0, zero
    jal func_0025E580
    daddu a1, s1, zero
    daddu a0, s3, zero
L00279920:
    daddu a1, s0, zero
    jal func_0025E7D0
    addiu a2, zero, 0x1
    addiu a0, s3, 0x4
    jal func_0025E5F0
    daddu a1, s0, zero
    lw v1, 0x8(s5)
L0027993C:
    lwc1 $f0, 0x0(v0)
    lwc1 $f20, 0x4(v0)
    lw a0, 0x4(s5)
    lwc1 $f21, 0x8(v0)
    lwc1 $f22, 0xC(v0)
    dsll32 v1, v1, 2
    lwc1 $f23, 0x10(v0)
    dsrl32 v1, v1, 2
    lwc1 $f24, 0x14(v0)
    lwc1 $f25, 0x18(v0)
    lwc1 $f26, 0x1C(v0)
    lwc1 $f27, 0x20(v0)
    lwc1 $f28, 0x24(v0)
    lwc1 $f29, 0x28(v0)
    lwc1 $f30, 0x2C(v0)
    swc1 $f0, 0xDC(sp)
    swc1 $f0, 0x1A0(sp)
    swc1 $f20, 0x1A4(sp)
    swc1 $f21, 0x1A8(sp)
    swc1 $f22, 0x1AC(sp)
    swc1 $f23, 0x1B0(sp)
    swc1 $f24, 0x1B4(sp)
    swc1 $f25, 0x1B8(sp)
    swc1 $f26, 0x1BC(sp)
    swc1 $f27, 0x1C0(sp)
    swc1 $f28, 0x1C4(sp)
    swc1 $f29, 0x1C8(sp)
    bne a0, v1, L002799BC
    swc1 $f30, 0x1CC(sp)
    daddu a0, s5, zero
    jal func_005484A0
    addiu a1, zero, 0x40
L002799BC:
    lwc1 $f0, 0x1A0(sp)
    lw v1, 0x4(s5)
    abs.s $f0, $f0
    addiu v0, v1, 0x1
    add.s $f31, $f31, $f0
    sw v0, 0x4(s5)
    lw v0, 0x0(s5)
    sll v1, v1, 6
    lwc1 $f0, 0xDC(sp)
    addu v0, v0, v1
    sw s0, 0x0(v0)
    swc1 $f0, 0x10(v0)
    swc1 $f20, 0x14(v0)
    swc1 $f21, 0x18(v0)
    swc1 $f22, 0x1C(v0)
    swc1 $f23, 0x20(v0)
    swc1 $f24, 0x24(v0)
    swc1 $f25, 0x28(v0)
    swc1 $f26, 0x2C(v0)
    swc1 $f27, 0x30(v0)
    swc1 $f28, 0x34(v0)
    swc1 $f29, 0x38(v0)
    swc1 $f30, 0x3C(v0)
    lwc1 $f2, 0x170(sp)
    lwc1 $f1, 0x174(sp)
    lwc1 $f0, 0x178(sp)
    swc1 $f2, 0x140(sp)
    swc1 $f1, 0x144(sp)
    swc1 $f0, 0x148(sp)
    lwc1 $f2, 0x17C(sp)
    lwc1 $f1, 0x180(sp)
    lwc1 $f0, 0x184(sp)
    swc1 $f2, 0x14C(sp)
    swc1 $f1, 0x150(sp)
    swc1 $f0, 0x154(sp)
    lwc1 $f2, 0x188(sp)
    lwc1 $f1, 0x18C(sp)
    lwc1 $f0, 0x190(sp)
    swc1 $f2, 0x158(sp)
    swc1 $f1, 0x15C(sp)
    swc1 $f0, 0x160(sp)
    lwc1 $f2, 0x194(sp)
    lwc1 $f1, 0x198(sp)
    lwc1 $f0, 0x19C(sp)
    swc1 $f2, 0x164(sp)
    swc1 $f1, 0x168(sp)
    swc1 $f0, 0x16C(sp)
    lw v0, 0x1C(s3)
    addu v0, v0, s0
    lb v0, 0x0(v0)
    andi v0, v0, 0x2
    beql v0, zero, L00279AA4
    sll v1, s0, 1
    daddu a1, s0, zero
    jal func_00545270
    daddu a0, s3, zero
    b L00279AB8
    lwc1 $f0, 0x0(v0)
L00279AA4:
    lw v0, 0x10(s3)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    lwc1 $f0, 0x0(v0)
L00279AB8:
    swc1 $f0, 0x170(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x174(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x178(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x17C(sp)
    lwc1 $f0, 0x10(v0)
    swc1 $f0, 0x180(sp)
    lwc1 $f0, 0x14(v0)
    swc1 $f0, 0x184(sp)
    lwc1 $f0, 0x18(v0)
    swc1 $f0, 0x188(sp)
    lwc1 $f0, 0x1C(v0)
    swc1 $f0, 0x18C(sp)
    lwc1 $f0, 0x20(v0)
    swc1 $f0, 0x190(sp)
    lwc1 $f0, 0x24(v0)
    swc1 $f0, 0x194(sp)
    lwc1 $f0, 0x28(v0)
    swc1 $f0, 0x198(sp)
    lwc1 $f0, 0x2C(v0)
    blez s2, L00279B70
    swc1 $f0, 0x19C(sp)
    addiu a0, sp, 0x120
    jal CVector_Construct15
    addiu a1, sp, 0x140
    addiu a0, sp, 0x110
    jal CVector_Construct15
    addiu a1, sp, 0x170
    addiu a0, sp, 0x100
    addiu a1, sp, 0x120
    jal func_000ED2F0
    addiu a2, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    jal func_001F93A0
    sw v0, 0x12C(sp)
L00279B70:
    addiu s2, s2, 0x1
L00279B74:
    slt v0, s2, s6
    bnel v0, zero, L0027986C
    sll v0, s2, 2
    lw v0, 0x4(s5)
    lui a2, 0x7C
    addiu a0, sp, 0xE0
    addiu a1, s5, 0x20
    addiu a2, a2, 0x2DD0
    sw v0, 0x10(s5)
    swc1 $f31, 0x14(s5)
    swc1 $f31, 0x18(s5)
    jal func_000DB420
    sw zero, 0x1C(s5)
    lui a0, 0x85
    addiu v1, zero, 0x1
    addiu a0, a0, -0x5D40
    sw a0, 0xEC(sp)
    sw v1, 0xC(s5)
L00279BBC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    ld ra, 0xC0(sp)
    lwc1 $f31, 0x2C(sp)
    lq fp, 0xB0(sp)
    lwc1 $f30, 0x28(sp)
    lq s7, 0xA0(sp)
    lwc1 $f29, 0x24(sp)
    lq s6, 0x90(sp)
    lwc1 $f28, 0x20(sp)
    lq s5, 0x80(sp)
    lwc1 $f27, 0x1C(sp)
    lq s4, 0x70(sp)
    lwc1 $f26, 0x18(sp)
    lq s3, 0x60(sp)
    lwc1 $f25, 0x14(sp)
    lq s2, 0x50(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

