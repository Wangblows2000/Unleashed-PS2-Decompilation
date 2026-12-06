/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D2990(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BE0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FDA10(void);
extern "C" void func_000FE1A0(void);
extern "C" void func_0010D300(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001EF220(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FE9D0(void);
extern "C" void func_001FEA90(void);
extern "C" void func_001FEE70(void);
extern "C" void func_001FEF90(void);
extern "C" void func_00201C40(void);
extern "C" void func_00201E80(void);
extern "C" void CCharacterProxy_Construct(void);
extern "C" void func_002115A0(void);
extern "C" void func_00211700(void);
extern "C" void func_00213000(void);
extern "C" void func_00213010(void);
extern "C" void func_00248930(void);
extern "C" void func_00249670(void);
extern "C" void func_0024B5A0(void);
extern "C" void func_0024BD90(void);
extern "C" void func_0024C420(void);
extern "C" void func_00253730(void);
extern "C" void func_00260540(void);
extern "C" void func_0029BBE0(void);
extern "C" void func_0029BC80(void);
extern "C" void func_0029BCA0(void);
extern "C" void func_0029BE30(void);
extern "C" void func_002AF0C0(void);
extern "C" void func_002BD1C0(void);
extern "C" void func_002BD5D0(void);
extern "C" void func_002F7040(void);
extern "C" void func_002F7090(void);
extern "C" void func_002F70D0(void);
extern "C" void func_002F7110(void);
extern "C" void func_002F7250(void);
extern "C" void func_002F72B0(void);
extern "C" void func_002F72F0(void);
extern "C" void func_003D9A30(void);
extern "C" void func_003D9C30(void);
extern "C" void func_003ECD60(void);
extern "C" void func_003ED130(void);
extern "C" void func_003ED170(void);
extern "C" void func_003ED1E0(void);
extern "C" void func_00424740(void);
extern "C" void ClassRadarMap_Construct(void);
extern "C" void func_00539830(void);
extern "C" void func_00552A30(void);
extern "C" void hkpBoxShape_Construct(void);
extern "C" void hkpCapsuleShape_Construct(void);
extern "C" void hkpCylinderShape_Construct(void);
extern "C" void hkpSphereShape_Construct(void);
#pragma schedule off
extern "C" asm void CEvilSonic_vfunc02(void) {
    addiu sp, sp, -0x360
    addiu a1, zero, 0x40
    sd ra, 0x40(sp)
    addiu a2, zero, 0x26
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x126C(a0)
    sw zero, 0x14C0(a0)
    swc1 $f0, 0x14C4(a0)
    sw zero, 0x14C8(a0)
    lw v0, -0x4EAC(gp)
    lwc1 $f0, 0x1270(v0)
    swc1 $f0, 0x3FC(v0)
    lw a0, -0x5018(gp)
    jal func_00552A30
    mov.s $f20, $f12
    addiu v1, zero, 0x40
    daddu a0, v0, zero
    beqz a0, L00246688
    sh v1, 0x4(v0)
    lwc1 $f0, -0x7D08(gp)
    addiu a1, sp, 0x1E0
    lwc1 $f12, -0x7C9C(gp)
    addiu a2, sp, 0x1F0
    sw zero, 0x1F0(sp)
    swc1 $f0, 0x1F4(sp)
    sw zero, 0x1F8(sp)
    swc1 $f12, 0x1E4(sp)
    sw zero, 0x1FC(sp)
    sw zero, 0x1E0(sp)
    sw zero, 0x1E8(sp)
    jal hkpCapsuleShape_Construct
    sw zero, 0x1EC(sp)
    daddu a0, v0, zero
L00246688:
    sw a0, 0x374(s1)
    daddu a1, zero, zero
    jal func_00249670
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_0024C420
    addiu a1, s1, 0x1DA0
    lui a2, 0x7C
    addiu a0, sp, 0x1D0
    addiu a1, s1, 0x1DB0
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, zero, zero
    jal func_00248930
    sw v0, 0x1DC(sp)
    daddu s0, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x1B0
    beqz v0, L00246714
    nop
    beqz s1, L002466F0
    daddu a1, s1, zero
    addiu a1, s1, 0x20
L002466F0:
    lw a2, 0x374(s1)
    lui a3, 0x7C
    lui t0, 0x7C
    daddu t1, s0, zero
    daddu a0, v0, zero
    addiu a3, a3, 0x2DD0
    addiu t0, t0, 0x2DC0
    jal CCharacterProxy_Construct
    addiu t2, s1, 0x14C0
L00246714:
    lui a1, 0x7C
    sw v0, 0x55C(s1)
    addiu a0, sp, 0x350
    jal func_000DCC90
    addiu a1, a1, 0x7EE0
    lw a0, 0x55C(s1)
    jal func_00201C40
    addiu a1, sp, 0x350
    addiu a0, sp, 0x350
    jal func_000D2760
    addiu a1, zero, -0x1
    mtc1 zero, $f12
    jal func_00213000
    lw a0, 0x55C(s1)
    jal func_00213010
    lw a0, 0x55C(s1)
    lui v0, 0x85
    sw zero, 0x1C0(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x1C8(sp)
    swc1 $f0, 0x1C4(sp)
    sw v0, 0x1CC(sp)
    lw a0, 0x55C(s1)
    jal func_002115A0
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    lw a0, 0x55C(s1)
    jal func_00211700
    addiu a1, a1, 0x2DC0
    lui v0, 0x7C
    lui v1, 0x85
    lwc1 $f21, 0x7E60(v0)
    lw a0, 0x55C(s1)
    lwc1 $f13, -0x7EFC(gp)
    addiu a1, s1, 0x2740
    lwc1 $f17, -0x7EB0(gp)
    addiu v1, v1, -0x5D40
    lui v0, 0x40A0
    sw a1, 0xBC(a0)
    mtc1 v0, $f12
    sw v1, 0x34C(sp)
    addiu a0, s1, 0x14D0
    addiu a1, sp, 0x340
    mov.s $f15, $f12
    sw zero, 0x340(sp)
    mov.s $f14, $f13
    sw zero, 0x344(sp)
    mov.s $f16, $f13
    sw zero, 0x348(sp)
    jal func_002BD1C0
    mov.s $f18, $f21
    jal func_001FE690
    addiu a0, sp, 0x1B0
    daddu s0, v0, zero
    addiu a0, sp, 0x1A0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x2E
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a1, v0, zero
    jal func_002BD5D0
    addiu a0, s1, 0x14D0
    lwc1 $f13, -0x7EFC(gp)
    lui v0, 0x40A0
    lwc1 $f17, -0x7EB0(gp)
    addiu a0, s1, 0x1830
    mtc1 v0, $f12
    addiu a1, sp, 0x340
    mov.s $f18, $f21
    mov.s $f15, $f12
    mov.s $f14, $f13
    jal func_002BD1C0
    mov.s $f16, $f13
    jal func_001FE690
    addiu a0, sp, 0x190
    daddu s0, v0, zero
    addiu a0, sp, 0x180
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x2E
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a1, v0, zero
    jal func_002BD5D0
    addiu a0, s1, 0x1830
    lui v0, 0xBF00
    lui v1, 0x85
    mtc1 v0, $f13
    sw v0, 0x338(sp)
    lui v0, 0x3F00
    addiu v1, v1, -0x5D40
    mtc1 v0, $f12
    sw v1, 0x34C(sp)
    lwc1 $f14, -0x7EFC(gp)
    lui v0, 0x7C
    lwc1 $f18, 0x7E68(v0)
    sw v1, 0x33C(sp)
    addiu a0, s1, 0x1680
    addiu a1, sp, 0x330
    mov.s $f15, $f12
    sw zero, 0x330(sp)
    mov.s $f16, $f13
    sw zero, 0x334(sp)
    jal func_002BD1C0
    mov.s $f17, $f14
    jal func_001FE690
    addiu a0, sp, 0x170
    daddu s0, v0, zero
    addiu a0, sp, 0x160
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x2E
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a1, v0, zero
    jal func_002BD5D0
    addiu a0, s1, 0x1680
    lui v0, 0x85
    addiu a0, s1, 0x19E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    lwc1 $f12, -0x6C4C(gp)
    sw v0, 0x33C(sp)
    lwc1 $f13, -0x6C48(gp)
    sw v0, 0x32C(sp)
    lwc1 $f14, -0x6C44(gp)
    sw zero, 0x320(sp)
    lwc1 $f15, -0x6C40(gp)
    sw zero, 0x324(sp)
    lwc1 $f16, -0x6C3C(gp)
    lwc1 $f17, -0x6C38(gp)
    lwc1 $f18, -0x6C34(gp)
    jal func_002BD1C0
    sw zero, 0x328(sp)
    jal func_001FE690
    addiu a0, sp, 0x150
    daddu s0, v0, zero
    addiu a0, sp, 0x140
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x27
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a1, v0, zero
    jal func_002BD5D0
    addiu a0, s1, 0x19E0
    lui v0, 0x85
    lui a3, 0x76
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x96C
    sw v0, 0x32C(sp)
    daddu a1, s1, zero
    addiu a2, zero, 0x2
    addiu a3, a3, -0x21C8
    jal func_000D2990
    addiu t0, zero, 0x12C
    lui a3, 0x76
    lui v0, 0x200
    addiu a0, s1, 0x9C4
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, a3, -0x21B8
    jal func_000D2990
    ori t0, v0, 0x3E8
    lui a3, 0x76
    addiu a0, s1, 0xA1C
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, a3, -0x21A8
    jal func_000D2990
    addiu t0, zero, 0x33
    addiu a0, s1, 0x938
    jal func_0029BBE0
    addiu a1, zero, 0x1
    addiu v0, zero, -0x64
    addiu a0, s1, 0x938
    sw v0, 0x940(s1)
    jal func_0029BC80
    addiu a1, zero, 0x64
    addiu a0, s1, 0x938
    jal func_0029BC80
    addiu a1, zero, 0x65
    jal func_0029BCA0
    addiu a0, s1, 0x938
    lw a2, 0x51C(s1)
    lw a1, 0x518(s1)
    jal func_0029BE30
    addiu a0, s1, 0x938
    jal func_0024BD90
    daddu a0, s1, zero
    lw t9, 0x860(s1)
    mtc1 zero, $f12
    lw t9, 0x18(t9)
    jalr ra, t9
    addiu a0, s1, 0x860
    lui a1, 0x76
    lui a3, 0x76
    addiu a0, s1, 0x1BA0
    addiu a1, a1, -0x2188
    addiu a2, zero, 0x5
    addiu a3, a3, -0x218C
    addiu t0, zero, 0x4
    jal func_002AF0C0
    addiu t1, s1, 0x860
    lui a1, 0x76
    lui a3, 0x76
    addiu a0, s1, 0x1CA0
    addiu a1, a1, -0x2168
    addiu a2, zero, 0x5
    addiu a3, a3, -0x216C
    addiu t0, zero, 0x4
    jal func_002AF0C0
    addiu t1, s1, 0x860
    lui a1, 0x7C
    addiu a0, s1, 0x860
    jal func_00260540
    addiu a1, a1, 0x7EF0
    sw v0, 0x3C4(s1)
    jal func_001FE690
    addiu a0, sp, 0x130
    daddu s0, v0, zero
    addiu a0, sp, 0x120
    addiu a1, zero, 0x23
    addiu a2, zero, 0x12
    jal func_001FEA90
    addiu a3, zero, 0x1B
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lwc1 $f0, -0x7BAC(gp)
    daddu s0, v0, zero
    lwc1 $f1, -0x7BA8(gp)
    lw a0, -0x5018(gp)
    lui v1, 0xBF00
    lui v0, 0x3F00
    addiu a1, zero, 0x40
    sw v1, 0x318(sp)
    swc1 $f1, 0x310(sp)
    addiu a2, zero, 0x26
    sw v0, 0x300(sp)
    swc1 $f0, 0x314(sp)
    swc1 $f0, 0x304(sp)
    sw zero, 0x31C(sp)
    sw zero, 0x308(sp)
    jal func_00552A30
    sw zero, 0x30C(sp)
    addiu v1, zero, 0x40
    daddu a2, v0, zero
    beqz a2, L00246B24
    sh v1, 0x4(v0)
    lwc1 $f12, -0x7DB8(gp)
    daddu a0, a2, zero
    addiu a1, sp, 0x310
    jal hkpCapsuleShape_Construct
    addiu a2, sp, 0x300
    daddu a2, v0, zero
L00246B24:
    lui a1, 0x7C
    addiu a0, s1, 0x1E60
    addiu a1, a1, 0x7F00
    jal func_002F7090
    daddu a3, s0, zero
    lui a2, 0x7C
    addiu a0, s1, 0x1E60
    addiu a1, s1, 0x860
    jal func_002F7250
    addiu a2, a2, 0x7EA0
    lui a2, 0x7C
    addiu a0, s1, 0x1E60
    addiu a1, s1, 0x860
    addiu a2, a2, 0x7E70
    jal func_002F72B0
    daddu a3, zero, zero
    lwc1 $f0, -0x7BA8(gp)
    lui v0, 0x3F00
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x40
    sw v0, 0x2F0(sp)
    addiu a2, zero, 0x26
    swc1 $f0, 0x2F4(sp)
    sw zero, 0x2F8(sp)
    swc1 $f0, 0x2E4(sp)
    sw zero, 0x2FC(sp)
    sw zero, 0x2E0(sp)
    sw zero, 0x2E8(sp)
    jal func_00552A30
    sw zero, 0x2EC(sp)
    addiu v1, zero, 0x40
    daddu a2, v0, zero
    beqz a2, L00246BC4
    sh v1, 0x4(v0)
    lwc1 $f12, -0x7DB8(gp)
    daddu a0, a2, zero
    addiu a1, sp, 0x2F0
    jal hkpCapsuleShape_Construct
    addiu a2, sp, 0x2E0
    daddu a2, v0, zero
L00246BC4:
    lui a1, 0x7C
    addiu a0, s1, 0x1EF0
    addiu a1, a1, 0x7F08
    jal func_002F7090
    daddu a3, s0, zero
    lui a2, 0x7C
    addiu a0, s1, 0x1EF0
    addiu a1, s1, 0x860
    jal func_002F7250
    addiu a2, a2, 0x7ED8
    lui a2, 0x7C
    addiu a0, s1, 0x1EF0
    addiu a1, s1, 0x860
    addiu a2, a2, 0x7EA8
    jal func_002F72B0
    daddu a3, zero, zero
    lwc1 $f1, -0x7BA4(gp)
    lw a0, -0x5018(gp)
    lwc1 $f0, -0x7BA0(gp)
    addiu a1, zero, 0x60
    addiu a2, zero, 0x26
    sw zero, 0x2D4(sp)
    swc1 $f1, 0x2D0(sp)
    sw zero, 0x2D8(sp)
    swc1 $f0, 0x2C0(sp)
    sw zero, 0x2DC(sp)
    sw zero, 0x2C4(sp)
    sw zero, 0x2C8(sp)
    jal func_00552A30
    sw zero, 0x2CC(sp)
    addiu v1, zero, 0x60
    daddu a2, v0, zero
    beqz a2, L00246C68
    sh v1, 0x4(v0)
    lwc1 $f12, -0x7B9C(gp)
    daddu a0, a2, zero
    lwc1 $f13, -0x6D90(gp)
    addiu a1, sp, 0x2D0
    jal hkpCylinderShape_Construct
    addiu a2, sp, 0x2C0
    daddu a2, v0, zero
L00246C68:
    lui a1, 0x7C
    addiu a0, s1, 0x1F80
    addiu a1, a1, 0x7F10
    jal func_002F7040
    daddu a3, s0, zero
    lui a2, 0x7C
    addiu a0, s1, 0x1F80
    addiu a1, s1, 0x860
    jal func_002F7250
    addiu a2, a2, 0x7F18
    lui a2, 0x7C
    addiu a0, s1, 0x1F80
    addiu a1, s1, 0x860
    addiu a2, a2, 0x7F20
    jal func_002F72B0
    addiu a3, zero, 0x1
    lui v0, 0x4000
    addiu a1, zero, 0x60
    sw v0, 0x1F8C(s1)
    lwc1 $f1, -0x7B98(gp)
    lwc1 $f0, -0x7C9C(gp)
    lw a0, -0x5018(gp)
    addiu a2, zero, 0x26
    sw zero, 0x2B0(sp)
    swc1 $f1, 0x2B4(sp)
    sw zero, 0x2B8(sp)
    swc1 $f0, 0x2A4(sp)
    sw zero, 0x2BC(sp)
    sw zero, 0x2A0(sp)
    sw zero, 0x2A8(sp)
    jal func_00552A30
    sw zero, 0x2AC(sp)
    addiu v1, zero, 0x60
    daddu a2, v0, zero
    beqz a2, L00246D18
    sh v1, 0x4(v0)
    lwc1 $f13, -0x6D90(gp)
    lui v0, 0x4040
    daddu a0, a2, zero
    addiu a1, sp, 0x2B0
    mtc1 v0, $f12
    jal hkpCylinderShape_Construct
    addiu a2, sp, 0x2A0
    daddu a2, v0, zero
L00246D18:
    lui a1, 0x7C
    addiu a0, s1, 0x2010
    addiu a1, a1, 0x7F28
    jal func_002F7040
    daddu a3, s0, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x40
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu a2, v0, zero
    beqz a2, L00246D64
    sh v1, 0x4(v0)
    lwc1 $f12, -0x7DB8(gp)
    daddu a0, a2, zero
    addiu a1, sp, 0x2B0
    jal hkpCapsuleShape_Construct
    addiu a2, sp, 0x2A0
    daddu a2, v0, zero
L00246D64:
    lui a1, 0x7C
    addiu a0, s1, 0x21C0
    addiu a1, a1, 0x7F30
    jal func_002F7090
    daddu a3, s0, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x40
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu a2, v0, zero
    beqz a2, L00246DB0
    sh v1, 0x4(v0)
    lwc1 $f12, -0x7DB8(gp)
    daddu a0, a2, zero
    addiu a1, sp, 0x2B0
    jal hkpCapsuleShape_Construct
    addiu a2, sp, 0x2A0
    daddu a2, v0, zero
L00246DB0:
    lui a1, 0x7C
    addiu a0, s1, 0x2250
    addiu a1, a1, 0x7F40
    jal func_002F7090
    daddu a3, s0, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L00246DF8
    sh v1, 0x4(v0)
    lui v0, 0x3FC0
    mtc1 v0, $f12
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L00246DF8:
    lui a1, 0x7C
    addiu a0, s1, 0x20A0
    addiu a1, a1, 0x7F50
    jal func_002F70D0
    daddu a3, s0, zero
    lui a2, 0x7C
    addiu a0, s1, 0x20A0
    addiu a1, s1, 0x860
    jal func_002F7250
    addiu a2, a2, 0x7EF0
    lwc1 $f0, -0x7B94(gp)
    lui v0, 0x3F00
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x60
    sw v0, 0x290(sp)
    addiu a2, zero, 0x26
    swc1 $f0, 0x294(sp)
    sw zero, 0x298(sp)
    swc1 $f0, 0x284(sp)
    sw zero, 0x29C(sp)
    sw zero, 0x280(sp)
    sw zero, 0x288(sp)
    jal func_00552A30
    sw zero, 0x28C(sp)
    addiu v1, zero, 0x60
    daddu a2, v0, zero
    beqz a2, L00246E84
    sh v1, 0x4(v0)
    lwc1 $f12, -0x7DB8(gp)
    daddu a0, a2, zero
    lwc1 $f13, -0x6D90(gp)
    addiu a1, sp, 0x290
    jal hkpCylinderShape_Construct
    addiu a2, sp, 0x280
    daddu a2, v0, zero
L00246E84:
    lui a1, 0x7C
    addiu a0, s1, 0x2130
    addiu a1, a1, 0x7F58
    jal func_002F7040
    daddu a3, s0, zero
    lui a2, 0x7C
    addiu a0, s1, 0x2130
    addiu a1, s1, 0x860
    jal func_002F7250
    addiu a2, a2, 0x7EF0
    lui a2, 0x7C
    addiu a0, s1, 0x2130
    addiu a1, s1, 0x860
    addiu a2, a2, 0x7F60
    jal func_002F72B0
    addiu a3, zero, 0x1
    lui v0, 0x4000
    addiu a0, sp, 0x110
    jal func_001FE690
    sw v0, 0x213C(s1)
    daddu s2, v0, zero
    addiu a0, sp, 0x100
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x8
    daddu a1, s2, zero
    daddu a0, s0, zero
    jal func_001FEF90
    daddu a2, v0, zero
    lw a0, -0x5018(gp)
    daddu s2, v0, zero
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L00246F2C
    sh v1, 0x4(v0)
    lui v0, 0x3F00
    mtc1 v0, $f12
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L00246F2C:
    lui a1, 0x7C
    daddu a3, s2, zero
    addiu a0, s1, 0x2370
    jal func_002F70D0
    addiu a1, a1, 0x7F68
    jal func_001FE690
    addiu a0, sp, 0xF0
    daddu s2, v0, zero
    addiu a0, sp, 0xE0
    addiu a1, zero, 0x12
    jal func_001FE9D0
    addiu a2, zero, 0x1B
    daddu a0, s2, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a0, -0x5018(gp)
    daddu s2, v0, zero
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L00246FA0
    sh v1, 0x4(v0)
    lui v0, 0x3F00
    mtc1 v0, $f12
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L00246FA0:
    lui a1, 0x7C
    daddu a3, s2, zero
    addiu a0, s1, 0x2400
    jal func_002F70D0
    addiu a1, a1, 0x7F78
    lui a2, 0x7C
    addiu a0, s1, 0x2400
    addiu a1, s1, 0x860
    jal func_002F7250
    addiu a2, a2, 0x7F60
    jal func_001FE690
    addiu a0, sp, 0xD0
    daddu s2, v0, zero
    addiu a0, sp, 0xC0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x1B
    daddu a0, s2, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a0, -0x5018(gp)
    daddu s2, v0, zero
    addiu a1, zero, 0x60
    addiu a2, zero, 0x26
    sw zero, 0x270(sp)
    sw zero, 0x274(sp)
    sw zero, 0x278(sp)
    sw zero, 0x27C(sp)
    sw zero, 0x260(sp)
    sw zero, 0x264(sp)
    sw zero, 0x268(sp)
    jal func_00552A30
    sw zero, 0x26C(sp)
    addiu v1, zero, 0x60
    daddu a2, v0, zero
    beqz a2, L00247050
    sh v1, 0x4(v0)
    lwc1 $f13, -0x6D90(gp)
    lui v0, 0x3F00
    daddu a0, a2, zero
    addiu a1, sp, 0x270
    mtc1 v0, $f12
    jal hkpCylinderShape_Construct
    addiu a2, sp, 0x260
    daddu a2, v0, zero
L00247050:
    lui a1, 0x7C
    daddu a3, s2, zero
    addiu a0, s1, 0x2490
    jal func_002F7040
    addiu a1, a1, 0x7F90
    lui v0, 0xBF80
    lw a0, -0x5018(gp)
    sw v0, 0x254(sp)
    addiu a1, zero, 0x60
    lui v0, 0x4080
    addiu a2, zero, 0x26
    sw v0, 0x244(sp)
    sw zero, 0x250(sp)
    sw zero, 0x258(sp)
    sw zero, 0x25C(sp)
    sw zero, 0x240(sp)
    sw zero, 0x248(sp)
    jal func_00552A30
    sw zero, 0x24C(sp)
    addiu v1, zero, 0x60
    daddu a2, v0, zero
    beqz a2, L002470CC
    sh v1, 0x4(v0)
    lwc1 $f13, -0x6D90(gp)
    lui v0, 0x40A0
    daddu a0, a2, zero
    addiu a1, sp, 0x250
    mtc1 v0, $f12
    jal hkpCylinderShape_Construct
    addiu a2, sp, 0x240
    daddu a2, v0, zero
L002470CC:
    lui a1, 0x7C
    daddu a3, s0, zero
    addiu a0, s1, 0x2520
    jal func_002F7040
    addiu a1, a1, 0x7FA8
    jal func_001FE690
    addiu a0, sp, 0xB0
    daddu s0, v0, zero
    addiu a0, sp, 0xA0
    addiu a1, zero, 0x34
    jal func_001FE9D0
    addiu a2, zero, 0x8
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu s0, v0, zero
    lw a0, -0x5018(gp)
    lui v0, 0x3F00
    addiu a1, zero, 0x30
    sw v0, 0x230(sp)
    addiu a2, zero, 0x26
    sw v0, 0x234(sp)
    sw v0, 0x238(sp)
    jal func_00552A30
    sw zero, 0x23C(sp)
    addiu v1, zero, 0x30
    daddu a2, v0, zero
    beqz a2, L00247154
    sh v1, 0x4(v0)
    lwc1 $f12, -0x6D90(gp)
    daddu a0, a2, zero
    jal hkpBoxShape_Construct
    addiu a1, sp, 0x230
    daddu a2, v0, zero
L00247154:
    lui a1, 0x7C
    daddu a3, s0, zero
    addiu a0, s1, 0x25B0
    jal func_002F7110
    addiu a1, a1, 0x7FB0
    jal func_001FE690
    addiu a0, sp, 0x90
    daddu s0, v0, zero
    addiu a0, sp, 0x80
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x8
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    sw v0, 0x25D4(s1)
    daddu s0, zero, zero
    sll v0, s0, 3
L00247198:
    daddu a1, zero, zero
    addu v0, v0, s0
    daddu a2, s1, zero
    sll v0, v0, 4
    addu v0, s1, v0
    jal func_002F72F0
    addiu a0, v0, 0x1E60
    addiu s0, s0, 0x1
    slti v0, s0, 0xC
    bnel v0, zero, L00247198
    sll v0, s0, 3
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s0, v0, zero
    beql s0, zero, L002471F4
    daddu a0, s1, zero
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu a0, s0, zero
    jal func_00201E80
    daddu a1, v0, zero
    daddu s0, v0, zero
    daddu a0, s1, zero
L002471F4:
    jal func_001EF220
    sw s0, 0x568(s1)
    lwc1 $f13, -0x7BD8(gp)
    daddu a1, v0, zero
    mov.s $f12, $f20
    jal func_00253730
    addiu a0, s1, 0x2AB0
    jal func_000D6BE0
    addiu a0, zero, 0x2150
    lui a1, 0x24
    lui a2, 0x40
    daddu a0, v0, zero
    addiu a1, a1, 0x7420
    addiu a2, a2, -0x7260
    addiu a3, zero, 0x10A0
    jal func_00539830
    addiu t0, zero, 0x2
    lwc1 $f12, -0x7C9C(gp)
    sw v0, 0x574(s1)
    addiu a0, s1, 0x33C0
    jal func_003ECD60
    addiu a1, zero, 0x20
    lwc1 $f12, -0x7BA4(gp)
    addiu a0, s1, 0x33CC
    jal func_003ECD60
    addiu a1, zero, 0x40
    lwc1 $f12, -0x7BA4(gp)
    addiu a0, s1, 0x33D8
    jal func_003ECD60
    addiu a1, zero, 0x20
    jal func_00424740
    nop
    lui v0, 0x88
    addiu v1, zero, 0x1
    lw v0, -0x83C(v0)
    bnel v0, v1, L002472BC
    lb v0, 0x2F12(s1)
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnez v0, L002472B8
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x380
    beql v0, zero, L002472B8
    sw v0, 0x570(s1)
    jal ClassRadarMap_Construct
    daddu a0, v0, zero
    sw v0, 0x570(s1)
L002472B8:
    lb v0, 0x2F12(s1)
L002472BC:
    lw v1, 0x560(s1)
    sll v0, v0, 2
    addu v0, v0, v1
    lwc1 $f12, 0x5D0(v0)
    jal func_003D9A30
    addiu a0, s1, 0x2700
    lb v0, 0x2F13(s1)
    lw v1, 0x560(s1)
    sll v0, v0, 2
    addu v0, v0, v1
    lwc1 $f12, 0x5E4(v0)
    jal func_003D9C30
    addiu a0, s1, 0x2710
    lui v0, 0x88
    addiu v1, zero, 0x75
    lw a0, -0x7C0(v0)
    beql a0, v1, L00247320
    lwc1 $f0, 0x2718(s1)
    addiu v0, zero, 0x65
    beql a0, v0, L00247318
    lui v0, 0x41F0
    b L00247328
    lw v0, -0x5288(gp)
L00247318:
    b L00247324
    sw v0, 0x2704(s1)
L00247320:
    swc1 $f0, 0x2714(s1)
L00247324:
    lw v0, -0x5288(gp)
L00247328:
    addiu a1, zero, 0x14
    jal func_000FDA10
    addiu a0, v0, 0xCC
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x200
    lw v0, 0x218(sp)
    slti at, v0, 0x41
    bnel at, zero, L002473E8
    addiu a0, sp, 0x200
    lw a0, 0x340C(s1)
    beql a0, zero, L00247378
    addiu a0, zero, 0xB0
    beql a0, zero, L00247374
    sw zero, 0x340C(s1)
    jal func_003ED170
    addiu a1, zero, 0x1
    sw zero, 0x340C(s1)
    sw zero, 0x340C(s1)
L00247374:
    addiu a0, zero, 0xB0
L00247378:
    jal func_000D6BD0
    nop
    beql v0, zero, L00247394
    sw v0, 0x340C(s1)
    jal func_003ED130
    daddu a0, v0, zero
    sw v0, 0x340C(s1)
L00247394:
    addiu a0, sp, 0x50
    jal func_000FE1A0
    addiu a1, sp, 0x200
    addiu a0, sp, 0x200
    jal func_000FDA10
    daddu a1, zero, zero
    lw a1, 0x14(v0)
    lw a0, 0x340C(s1)
    jal func_003ED1E0
    addiu a2, sp, 0x50
    addiu a0, sp, 0x50
    jal func_000FD0C0
    addiu a1, zero, -0x1
    lui a3, 0x76
    addiu a0, s1, 0x9F0
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, a3, -0x2150
    jal func_000D2990
    addiu t0, zero, 0x136
    addiu a0, sp, 0x200
L002473E8:
    jal func_000FD0C0
    addiu a1, zero, -0x1
    lui v0, 0x41A0
    mtc1 v0, $f12
    jal func_0024B5A0
    daddu a0, s1, zero
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x360
}
#pragma schedule on
/* CEvilSonic_vfunc02 was func_002465F0 (address 0x002465F0); evidence: analysis/naming/names.csv */
