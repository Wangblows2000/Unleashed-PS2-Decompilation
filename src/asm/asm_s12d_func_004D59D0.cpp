/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D9510(void);
extern "C" void func_000DFAD0(void);
extern "C" void func_000E05F0(void);
extern "C" void func_000F60E0(void);
extern "C" void func_000F6240(void);
extern "C" void Matrix4_Multiply_InPlace(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA390(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_00299430(void);
extern "C" void func_00299450(void);
extern "C" void func_00299470(void);
extern "C" void func_0029E180(void);
extern "C" void func_004D4F10(void);
extern "C" void func_005182E0(void);
#pragma schedule off
extern "C" asm void func_004D59D0(void) {
    addiu sp, sp, -0x280
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x468(a0)
    beqz v1, L004D5DA4
    daddu s1, a0, zero
    lbu v1, 0x4BA(s1)
    beql v1, zero, L004D5DA8
    ld ra, 0x20(sp)
    lw v1, -0x5208(gp)
    lw v1, 0x0(v1)
    beql v1, zero, L004D5A0C
    daddu s0, zero, zero
    lw s0, 0x0(v1)
L004D5A0C:
    beqz s0, L004D5DA4
    nop
    lwc1 $f2, 0x14C(s0)
    addiu a0, sp, 0x220
    lwc1 $f1, 0x150(s0)
    addiu a1, s1, 0x370
    lwc1 $f0, 0x154(s0)
    swc1 $f2, 0x46C(s1)
    swc1 $f1, 0x470(s1)
    swc1 $f0, 0x474(s1)
    lwc1 $f2, 0x158(s0)
    lwc1 $f1, 0x15C(s0)
    lwc1 $f0, 0x160(s0)
    swc1 $f2, 0x478(s1)
    swc1 $f1, 0x47C(s1)
    swc1 $f0, 0x480(s1)
    lwc1 $f2, 0x164(s0)
    lwc1 $f1, 0x168(s0)
    lwc1 $f0, 0x16C(s0)
    swc1 $f2, 0x484(s1)
    swc1 $f1, 0x488(s1)
    swc1 $f0, 0x48C(s1)
    lw v0, 0x170(s0)
    sw v0, 0x490(s1)
    lwc1 $f2, 0x174(s0)
    lwc1 $f1, 0x178(s0)
    lwc1 $f0, 0x17C(s0)
    swc1 $f2, 0x494(s1)
    swc1 $f1, 0x498(s1)
    swc1 $f0, 0x49C(s1)
    lwc1 $f2, 0x180(s0)
    lwc1 $f1, 0x184(s0)
    lwc1 $f0, 0x188(s0)
    swc1 $f2, 0x4A0(s1)
    swc1 $f1, 0x4A4(s1)
    swc1 $f0, 0x4A8(s1)
    lwc1 $f0, 0x18C(s0)
    swc1 $f0, 0x4AC(s1)
    lwc1 $f0, 0x11C(s0)
    swc1 $f0, 0x4B0(s1)
    lwc1 $f0, 0x118(s0)
    jal func_00299470
    swc1 $f0, 0x4B4(s1)
    lwc1 $f2, 0x220(sp)
    addiu a0, sp, 0x210
    lwc1 $f1, 0x224(sp)
    addiu a1, s1, 0x370
    lwc1 $f0, 0x228(sp)
    swc1 $f2, 0x230(sp)
    swc1 $f1, 0x234(sp)
    jal func_00299450
    swc1 $f0, 0x238(sp)
    lwc1 $f2, 0x210(sp)
    addiu a0, sp, 0x200
    lwc1 $f1, 0x214(sp)
    addiu a1, s1, 0x370
    lwc1 $f0, 0x218(sp)
    swc1 $f2, 0x23C(sp)
    swc1 $f1, 0x240(sp)
    jal func_00299430
    swc1 $f0, 0x244(sp)
    lwc1 $f3, 0x200(sp)
    addiu a0, sp, 0x230
    lwc1 $f2, 0x204(sp)
    lwc1 $f0, 0x208(sp)
    swc1 $f3, 0x248(sp)
    swc1 $f2, 0x24C(sp)
    swc1 $f0, 0x250(sp)
    lwc1 $f1, -0x7ED0(gp)
    lwc1 $f0, 0x3B0(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_004D4F10
    sw v0, 0x254(sp)
    ld v0, 0x230(sp)
    lwc1 $f0, 0x238(sp)
    lw a3, 0x254(sp)
    lwc1 $f3, 0x270(sp)
    addiu a2, sp, 0x23C
    addiu a1, sp, 0x3C
    sd v0, 0x30(sp)
    addiu a0, zero, 0x6
    swc1 $f0, 0x38(sp)
    lwc1 $f2, 0x30(sp)
    lwc1 $f1, 0x34(sp)
    lwc1 $f0, 0x38(sp)
    swc1 $f2, 0x14C(s0)
    swc1 $f1, 0x150(s0)
    swc1 $f0, 0x154(s0)
L004D5B74:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    sb v0, 0x1(a1)
    addiu a2, a2, 0x2
    bgtz a0, L004D5B74
    addiu a1, a1, 0x2
    lwc1 $f2, 0x3C(sp)
    addiu a2, sp, 0x248
    lwc1 $f1, 0x40(sp)
    addiu a1, sp, 0x48
    lwc1 $f0, 0x44(sp)
    addiu a0, zero, 0x6
    swc1 $f2, 0x158(s0)
    swc1 $f1, 0x15C(s0)
    swc1 $f0, 0x160(s0)
L004D5BB8:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    sb v0, 0x1(a1)
    addiu a2, a2, 0x2
    bgtz a0, L004D5BB8
    addiu a1, a1, 0x2
    lwc1 $f2, 0x48(sp)
    addiu a2, sp, 0x258
    lwc1 $f1, 0x4C(sp)
    addiu a1, sp, 0x58
    lwc1 $f0, 0x50(sp)
    addiu a0, zero, 0x6
    swc1 $f2, 0x164(s0)
    swc1 $f1, 0x168(s0)
    swc1 $f0, 0x16C(s0)
    sw a3, 0x170(s0)
L004D5C00:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    sb v0, 0x1(a1)
    addiu a2, a2, 0x2
    bgtz a0, L004D5C00
    addiu a1, a1, 0x2
    lwc1 $f2, 0x58(sp)
    addiu a2, sp, 0x264
    lwc1 $f1, 0x5C(sp)
    addiu a1, sp, 0x64
    lwc1 $f0, 0x60(sp)
    addiu a0, zero, 0x6
    swc1 $f2, 0x174(s0)
    swc1 $f1, 0x178(s0)
    swc1 $f0, 0x17C(s0)
L004D5C44:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    sb v0, 0x1(a1)
    addiu a2, a2, 0x2
    bgtz a0, L004D5C44
    addiu a1, a1, 0x2
    lwc1 $f2, 0x64(sp)
    lui v1, 0x85
    lwc1 $f1, 0x68(sp)
    lui v0, 0x4120
    lwc1 $f0, 0x6C(sp)
    addiu v1, v1, -0x5D40
    swc1 $f2, 0x180(s0)
    daddu a0, s0, zero
    swc1 $f1, 0x184(s0)
    swc1 $f0, 0x188(s0)
    swc1 $f3, 0x18C(s0)
    lwc1 $f13, -0x7EE4(gp)
    sw v1, 0x20C(sp)
    mtc1 v0, $f12
    sw v1, 0x21C(sp)
    jal func_000F6240
    sw v1, 0x22C(sp)
    jal func_000F60E0
    daddu a0, s0, zero
    lw a0, -0x52C4(gp)
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    jal func_000D9510
    daddu a0, v0, zero
    lui a0, 0x87
    addiu a1, sp, 0x1C0
    jal func_000E05F0
    addiu a0, a0, 0x76C0
    addiu a0, sp, 0x180
    jal func_0029E180
    addiu a1, sp, 0x1C0
    lui a0, 0x8A
    addiu a1, sp, 0x180
    jal func_005182E0
    addiu a0, a0, -0x4C30
    beqz s0, L004D5D08
    nop
    jal func_000F60E0
    daddu a0, s0, zero
L004D5D08:
    lui a0, 0x87
    addiu a0, a0, 0x76C0
    beqz a0, L004D5D34
    nop
    lui v0, 0x3F80
    daddu a1, zero, zero
    mtc1 v0, $f12
    addiu a2, zero, 0x3
    mtc1 zero, $f13
    jal func_000DFAD0
    daddu a3, zero, zero
L004D5D34:
    lui a1, 0x7C
    addiu a0, s1, 0x510
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x140
    jal func_001FA410
    addiu a1, s1, 0x4E0
    addiu a0, s1, 0x510
    jal Matrix4_Multiply_InPlace
    addiu a1, sp, 0x140
    addiu a0, sp, 0x100
    jal func_001FA390
    addiu a1, s1, 0x500
    addiu a0, s1, 0x510
    jal Matrix4_Multiply_InPlace
    addiu a1, sp, 0x100
    addiu a0, sp, 0xC0
    jal func_001FA1B0
    addiu a1, s1, 0x4F0
    addiu a0, s1, 0x510
    jal Matrix4_Multiply_InPlace
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x80
    jal func_001FA410
    addiu a1, s1, 0x4D0
    addiu a0, s1, 0x510
    jal Matrix4_Multiply_InPlace
    addiu a1, sp, 0x80
L004D5DA4:
    ld ra, 0x20(sp)
L004D5DA8:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x280
}
#pragma schedule on

