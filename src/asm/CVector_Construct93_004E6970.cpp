/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D2990(void);
extern "C" void func_000DB420(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002E4BF0(void);
extern "C" void __construct_array(void);
#pragma schedule off
extern "C" asm void CVector_Construct93(void) {
    addiu sp, sp, -0x90
    addiu v0, zero, 0x2
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, t1, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    sw v0, 0x4(a0)
    daddu s0, t0, zero
    addiu v0, zero, -0x1
    sw v0, 0x8(a0)
    jal func_002E4BF0
    addiu a0, s4, 0xC
    sw zero, 0x10(s4)
    lui a1, 0x4E
    sw zero, 0x14(s4)
    lui a2, 0x4E
    sw zero, 0x18(s4)
    addiu a0, s4, 0x30
    sw zero, 0x1C(s4)
    addiu a1, a1, 0x6DE0
    sw zero, 0x20(s4)
    addiu a2, a2, 0x6D20
    addiu a3, zero, 0x70
    addiu t0, zero, 0x8
    jal __construct_array
    sw zero, 0x24(s4)
    lui v0, 0x85
    addiu v1, s4, 0x3B0
    addiu v0, v0, -0x5D40
    addiu a0, v1, 0x10
    jal func_001F94C0
    sw v0, 0x3CC(s4)
    lui a1, 0x4E
    lui a2, 0x4E
    addiu a0, s4, 0x3E0
    addiu a1, a1, 0x6CE0
    addiu a2, a2, 0x6C80
    addiu a3, zero, 0x30
    jal __construct_array
    addiu t0, zero, 0x3
    addiu v1, zero, -0x1
    lui v0, 0x85
    sw v1, 0x470(s4)
    addiu v0, v0, -0x5D40
    sw v1, 0x474(s4)
    addiu a0, s4, 0x4A0
    sw v1, 0x478(s4)
    sb zero, 0x47C(s4)
    sb zero, 0x47D(s4)
    sw zero, 0x480(s4)
    sw zero, 0x484(s4)
    sw v1, 0x490(s4)
    sw v1, 0x494(s4)
    sw v1, 0x498(s4)
    jal func_001F94C0
    sw v0, 0x4AC(s4)
    sw zero, 0x4B0(s4)
    lui v1, 0x85
    lui v0, 0x4234
    sw zero, 0x4B4(s4)
    sw v0, 0x4C0(s4)
    lui t1, 0x3F80
    addiu v0, zero, 0x2710
    lui a1, 0x21
    mtc1 v0, $f0
    lui a2, 0x21
    cvt.s.w $f0, $f0
    sw t1, 0x4C4(s4)
    addiu v1, v1, -0x5D40
    lui v0, 0x41C8
    addiu a0, s4, 0x698
    addiu a1, a1, 0x6C70
    addiu a2, a2, 0x6D00
    addiu a3, zero, 0x18
    addiu t0, zero, 0x5
    swc1 $f0, 0x4C8(s4)
    sw v1, 0x4DC(s4)
    lwc1 $f0, -0x7654(gp)
    sw zero, 0x4D0(s4)
    sw t1, 0x4D4(s4)
    sw zero, 0x4D8(s4)
    sw v1, 0x4EC(s4)
    sw zero, 0x4E0(s4)
    sw zero, 0x4E4(s4)
    sw v0, 0x4E8(s4)
    sw v1, 0x4FC(s4)
    sw zero, 0x4F0(s4)
    sw zero, 0x4F4(s4)
    sw zero, 0x4F8(s4)
    sw zero, 0x500(s4)
    sw zero, 0x504(s4)
    sw zero, 0x508(s4)
    swc1 $f0, 0x50C(s4)
    sw zero, 0x510(s4)
    sw zero, 0x514(s4)
    sw zero, 0x518(s4)
    sw zero, 0x51C(s4)
    sw zero, 0x520(s4)
    sw s0, 0x52C(s4)
    sw s2, 0x530(s4)
    sw s1, 0x534(s4)
    sw s5, 0x538(s4)
    sb zero, 0x53C(s4)
    sw zero, 0x674(s4)
    sw zero, 0x678(s4)
    sw zero, 0x67C(s4)
    jal __construct_array
    sw zero, 0x694(s4)
    jal DisplayerBase_Construct2
    addiu a0, s4, 0x710
    jal DisplayerBase_Construct2
    addiu a0, s4, 0x73C
    jal DisplayerBase_Construct2
    addiu a0, s4, 0x768
    sw zero, 0x794(s4)
    lui a3, 0x76
    sw zero, 0x7A8(s4)
    addiu a0, s4, 0x710
    sw zero, 0x7AC(s4)
    daddu a1, s3, zero
    sb zero, 0x7B0(s4)
    addiu a2, zero, 0xB
    addiu a3, a3, 0x7D70
    addiu t0, zero, 0x64
    jal func_000D2990
    sw s3, 0x0(s4)
    daddu a0, zero, zero
    addiu v1, zero, -0x1
L004E6B90:
    sll v0, a0, 2
    addu v0, s4, v0
    addiu a0, a0, 0x1
    sw v1, 0x798(v0)
    slti v0, a0, 0x2
    bnez v0, L004E6B90
    nop
    lui v1, 0x85
    lui v0, 0x88
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    lw v1, -0x3CDC(v0)
    bgez v1, L004E6BD0
    sra v0, v1, 1
    addiu v0, v1, 0x1
    sra v0, v0, 1
L004E6BD0:
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    lui v0, 0x88
    lw v1, -0x3CD8(v0)
    sra v0, v1, 1
    bgez v1, L004E6BF8
    swc1 $f0, 0x80(sp)
    addiu v0, v1, 0x1
    sra v0, v0, 1
L004E6BF8:
    mtc1 v0, $f0
    addiu a0, sp, 0x70
    cvt.s.w $f0, $f0
    addiu a1, s4, 0x4A0
    addiu a2, sp, 0x80
    sw zero, 0x88(sp)
    jal func_000DB420
    swc1 $f0, 0x84(sp)
    lui v0, 0x76
    lui v1, 0x85
    lwc1 $f2, 0x7D80(v0)
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7D84(v0)
    lui v0, 0x76
    lwc1 $f0, 0x7D88(v0)
    swc1 $f2, 0x7B8(s4)
    daddu v0, s4, zero
    swc1 $f1, 0x7BC(s4)
    swc1 $f0, 0x7C0(s4)
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on
/* CVector_Construct93 was func_004E6970 (address 0x004E6970); evidence: analysis/naming/names.csv */
