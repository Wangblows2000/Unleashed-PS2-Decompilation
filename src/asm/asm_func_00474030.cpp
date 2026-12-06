/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_001F8AC0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9E80(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FE690(void);
extern "C" void func_001FE6E0(void);
extern "C" void func_001FE730(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEF90(void);
extern "C" void func_0023AD20(void);
extern "C" void func_0023AD70(void);
extern "C" void func_0023B0A0(void);
extern "C" void func_00474640(void);
extern "C" void func_00552A30(void);
extern "C" void hkpCapsuleShape_Construct(void);
#pragma schedule off
extern "C" asm void func_00474030(void) {
    addiu sp, sp, -0x1B0
    lui v1, 0x7C
    sd ra, 0x50(sp)
    lui v0, 0x7C
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    addiu a0, sp, 0x140
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x2DC0(v1)
    lwc1 $f2, 0x2DC4(v0)
    lui v1, 0x7C
    lwc1 $f1, 0x2DC8(v1)
    lui v0, 0x7C
    swc1 $f0, 0x150(sp)
    lwc1 $f0, 0x2DCC(v0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f2, 0x154(sp)
    sw v1, 0x14C(sp)
    swc1 $f1, 0x158(sp)
    jal func_001F94C0
    swc1 $f0, 0x15C(sp)
    mtc1 zero, $f20
    jal func_0023AD20
    daddu a0, s3, zero
    daddu s1, zero, zero
    sll v1, s1, 3
L004740A8:
    lui v0, 0x76
    addu v1, v1, s1
    lui a1, 0x7C
    addiu v0, v0, 0x6390
    sll v1, v1, 2
    addiu a0, sp, 0x160
    addiu a1, a1, 0x2DE0
    jal func_001FA490
    addu s0, v0, v1
    lui v1, 0x7C
    lui v0, 0x7C
    lwc1 $f0, 0x2DC0(v1)
    lw a1, 0x4(s0)
    lwc1 $f2, 0x2DC4(v0)
    daddu a0, s3, zero
    addiu a2, sp, 0x160
    lui v1, 0x7C
    lwc1 $f1, 0x2DC8(v1)
    lui v0, 0x7C
    swc1 $f0, 0x150(sp)
    lwc1 $f0, 0x2DCC(v0)
    swc1 $f2, 0x154(sp)
    swc1 $f1, 0x158(sp)
    jal func_00474640
    swc1 $f0, 0x15C(sp)
    lw v1, 0x0(s0)
    addiu v0, zero, 0x2
    beql v1, v0, L00474248
    addiu a0, sp, 0x90
    addiu v0, zero, 0x1
    beql v1, v0, L004741C4
    addiu a0, sp, 0xD0
    beql v1, zero, L00474138
    addiu a0, sp, 0x110
    b L004742D8
    addiu a0, sp, 0x160
L00474138:
    jal func_001FE730
    addiu a1, zero, 0x10
    daddu s2, v0, zero
    jal func_001FE6E0
    addiu a0, sp, 0x100
    lw a0, -0x4FDC(gp)
    daddu a1, s2, zero
    jal func_001FEF90
    daddu a2, v0, zero
    daddu s2, v0, zero
    addiu a0, sp, 0xF0
    lui v0, 0x85
    addiu a1, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a2, zero, 0x3FFF
    sw v0, 0xEC(sp)
    lui v0, 0x3F80
    sw zero, 0xE4(sp)
    sw v0, 0xE0(sp)
    jal func_001F8AC0
    sw zero, 0xE8(sp)
    lwc1 $f1, 0xF0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xF4(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    swc1 $f1, 0x150(sp)
    lui v0, 0xC1A0
    swc1 $f0, 0x154(sp)
    lwc1 $f1, 0xF8(sp)
    lwc1 $f0, 0xFC(sp)
    mtc1 v0, $f20
    swc1 $f1, 0x158(sp)
    b L004742D4
    swc1 $f0, 0x15C(sp)
L004741C4:
    jal func_001FE690
    nop
    daddu s2, v0, zero
    addiu a0, sp, 0xC0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x13
    lw a0, -0x4FDC(gp)
    daddu a1, s2, zero
    jal func_001FEF90
    daddu a2, v0, zero
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA0
    sw v0, 0xAC(sp)
    addiu a2, zero, 0x3FFF
    lui v0, 0x3F80
    sw zero, 0xA4(sp)
    sw v0, 0xA0(sp)
    jal func_001F8AC0
    sw zero, 0xA8(sp)
    lwc1 $f1, 0xB0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xB4(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    swc1 $f1, 0x150(sp)
    swc1 $f0, 0x154(sp)
    lwc1 $f1, 0xB8(sp)
    lwc1 $f0, 0xBC(sp)
    swc1 $f1, 0x158(sp)
    swc1 $f0, 0x15C(sp)
    addiu a0, sp, 0x90
L00474248:
    jal func_001FE690
    nop
    daddu s2, v0, zero
    addiu a0, sp, 0x80
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x13
    lw a0, -0x4FDC(gp)
    daddu a1, s2, zero
    jal func_001FEF90
    daddu a2, v0, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu a1, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a2, zero, 0x3FFF
    sw v0, 0x6C(sp)
    lui v0, 0x3F80
    sw zero, 0x64(sp)
    sw v0, 0x60(sp)
    jal func_001F8AC0
    sw zero, 0x68(sp)
    lwc1 $f1, 0x70(sp)
    lui v0, 0x85
    lwc1 $f0, 0x74(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    swc1 $f1, 0x150(sp)
    swc1 $f0, 0x154(sp)
    lwc1 $f1, 0x78(sp)
    lwc1 $f0, 0x7C(sp)
    swc1 $f1, 0x158(sp)
    swc1 $f0, 0x15C(sp)
    lwc1 $f0, 0x6D4(s3)
    neg.s $f20, $f0
L004742D4:
    addiu a0, sp, 0x160
L004742D8:
    jal func_001F9E80
    addiu a1, sp, 0x150
    lwc1 $f1, 0x10(s0)
    lw a0, -0x5018(gp)
    lwc1 $f0, 0x8(s0)
    addiu a1, zero, 0x40
    lwc1 $f2, 0x1C(s0)
    addiu a2, zero, 0x26
    swc1 $f1, 0x138(sp)
    sw zero, 0x13C(sp)
    swc1 $f0, 0x130(sp)
    sw zero, 0x12C(sp)
    lwc1 $f1, 0x18(s0)
    lwc1 $f0, 0x14(s0)
    swc1 $f2, 0x128(sp)
    swc1 $f1, 0x124(sp)
    swc1 $f0, 0x120(sp)
    jal func_00552A30
    swc1 $f20, 0x134(sp)
    addiu v1, zero, 0x40
    daddu a0, v0, zero
    beqz a0, L00474348
    sh v1, 0x4(v0)
    lwc1 $f12, 0x20(s0)
    addiu a1, sp, 0x130
    jal hkpCapsuleShape_Construct
    addiu a2, sp, 0x120
    daddu a0, v0, zero
L00474348:
    lw v0, 0x0(s0)
    sll v0, v0, 2
    addu v0, s3, v0
    sw a0, 0x674(v0)
    lw a1, 0x4(s0)
    jal func_000DCC90
    addiu a0, sp, 0x1A0
    lw v0, 0x0(s0)
    daddu a0, s3, zero
    addiu a1, sp, 0x1A0
    daddu a3, s2, zero
    sll v0, v0, 2
    addu v0, s3, v0
    lw a2, 0x674(v0)
    jal func_0023AD70
    addiu t0, sp, 0x160
    lw v1, 0x0(s0)
    addiu a0, sp, 0x1A0
    addiu a1, zero, -0x1
    sll v1, v1, 2
    addu v1, s3, v1
    jal func_000D2760
    sw v0, 0x668(v1)
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x3
    bnel v0, zero, L004740A8
    sll v1, s1, 3
    daddu a0, s3, zero
    jal func_0023B0A0
    addiu a1, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x14C(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1B0
}
#pragma schedule on

