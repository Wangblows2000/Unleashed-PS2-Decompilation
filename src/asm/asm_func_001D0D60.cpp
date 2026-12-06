/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000FDA10(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016D9A0(void);
extern "C" void func_0016DF60(void);
extern "C" void func_0016EB80(void);
extern "C" void func_0017E2C0(void);
extern "C" void func_0017F4E0(void);
extern "C" void func_0017F770(void);
extern "C" void func_00184130(void);
extern "C" void func_001841B0(void);
extern "C" void func_00188FA0(void);
extern "C" void func_001D0180(void);
extern "C" void func_001D15B0(void);
extern "C" void func_001D15E0(void);
extern "C" void func_001D1710(void);
extern "C" void func_001D1740(void);
extern "C" void func_001D1810(void);
extern "C" void func_001D18B0(void);
extern "C" void func_001D1970(void);
extern "C" void func_001E0F30(void);
extern "C" void func_001E1440(void);
extern "C" void func_001E1910(void);
extern "C" void func_001E5440(void);
extern "C" void func_001E7450(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FE9D0(void);
extern "C" void func_001FEE70(void);
extern "C" void func_001FEF90(void);
extern "C" void func_00201C40(void);
extern "C" void func_00201EC0(void);
extern "C" void CCharacterProxy_Construct(void);
extern "C" void func_00213000(void);
extern "C" void func_00213030(void);
extern "C" void CSonicProxyListener_Construct(void);
extern "C" void func_00552A30(void);
extern "C" void hkpCylinderShape_Construct(void);
extern "C" void hkpSphereShape_Construct(void);
#pragma schedule off
extern "C" asm void func_001D0D60(void) {
    addiu sp, sp, -0x200
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    daddu s1, a1, zero
    sq s0, 0x10(sp)
    lui a1, 0x7C
    daddu s0, a3, zero
    addiu a1, a1, 0x2DC0
    jal func_00184130
    swc1 $f20, 0x0(sp)
    lui a1, 0x7C
    daddu a0, s4, zero
    addiu a1, a1, 0x2DC0
    jal func_001841B0
    addiu a2, zero, 0x1
    daddu a1, s1, zero
    daddu a0, s4, zero
    daddu a2, s3, zero
    jal func_0017F4E0
    daddu a3, s0, zero
    lw t9, 0x0(s4)
    lw t9, 0xCC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    daddu a0, s0, zero
    jal func_000FDA10
    daddu a1, zero, zero
    lw t9, 0x0(s4)
    lw a1, 0x14(v0)
    lw t9, 0xD0(t9)
    jalr ra, t9
    daddu a0, s4, zero
    lw t9, 0x0(s4)
    lw t9, 0x1C(t9)
    jalr ra, t9
    daddu a0, s4, zero
    daddu a0, s4, zero
    addiu a1, s4, 0x4B4
    jal func_0016EB80
    addiu a2, zero, 0x1
    jal func_001D18B0
    daddu a0, s4, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu s0, v0, zero
    beqz s0, L001D0E78
    sh v1, 0x4(v0)
    lw a0, 0x114(s4)
    addiu a1, sp, 0x1EC
    addiu a2, sp, 0x1E8
    jal func_00167510
    addiu a3, zero, 0xA2
    beql v0, zero, L001D0E6C
    lwc1 $f12, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1EC(sp)
    lwc1 $f1, 0x1E8(sp)
    mul.s $f12, $f1, $f0
L001D0E6C:
    jal hkpSphereShape_Construct
    daddu a0, s0, zero
    daddu s0, v0, zero
L001D0E78:
    sw s0, 0xDDC(s4)
    addiu a1, zero, 0x20
    lw a0, -0x5018(gp)
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a0, v0, zero
    beqz a0, L001D0EB0
    sh v1, 0x4(v0)
    lui v0, 0x3FC0
    mtc1 v0, $f12
    jal hkpSphereShape_Construct
    nop
    daddu a0, v0, zero
L001D0EB0:
    sw a0, 0xDE0(s4)
    jal func_000D6BD0
    addiu a0, zero, 0x8
    daddu s2, v0, zero
    beql s2, zero, L001D0F24
    daddu a1, s2, zero
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu s1, v0, zero
    jal func_001FE690
    addiu a0, sp, 0x160
    daddu s0, v0, zero
    addiu a0, sp, 0x170
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x16
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a2, 0xDDC(s4)
    lui a3, 0x7C
    lui t0, 0x7C
    daddu a0, s2, zero
    daddu a1, s1, zero
    addiu a3, a3, 0x2DD0
    addiu t0, t0, 0x2DC0
    jal func_00201EC0
    daddu t1, v0, zero
    daddu s2, v0, zero
    daddu a1, s2, zero
L001D0F24:
    jal func_001D1810
    addiu a0, sp, 0x198
    addiu a0, sp, 0x198
    jal func_0017F770
    addiu a1, s4, 0xD88
    addiu a0, sp, 0x198
    jal func_0017E2C0
    addiu a1, zero, -0x1
    addiu a0, zero, 0x8
    jal func_000D6BD0
    daddu s2, zero, zero
    daddu s1, v0, zero
    beql s1, zero, L001D0FD4
    daddu a1, s1, zero
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, -0x5D40
    sw zero, 0x130(sp)
    sw v0, 0x13C(sp)
    addiu s2, zero, 0x1
    lui v0, 0xBF00
    sw zero, 0x138(sp)
    jal func_001ECFA0
    sw v0, 0x134(sp)
    daddu s0, v0, zero
    jal func_001FE690
    addiu a0, sp, 0x140
    daddu s5, v0, zero
    addiu a0, sp, 0x150
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x17
    daddu a0, s5, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a2, 0xDE0(s4)
    lui t0, 0x7C
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a3, sp, 0x130
    addiu t0, t0, 0x2DC0
    jal func_00201EC0
    daddu t1, v0, zero
    daddu s1, v0, zero
    daddu a1, s1, zero
L001D0FD4:
    jal func_001D1810
    addiu a0, sp, 0x190
    addiu a0, sp, 0x190
    jal func_0017F770
    addiu a1, s4, 0xDC0
    addiu a0, sp, 0x190
    jal func_0017E2C0
    addiu a1, zero, -0x1
    beql s2, zero, L001D100C
    daddu a0, s4, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    daddu a0, s4, zero
L001D100C:
    jal func_001E0F30
    nop
    jal func_001E1440
    daddu a0, s4, zero
    jal func_001E1910
    daddu a0, s4, zero
    addiu v0, zero, 0x1
    daddu a0, s4, zero
    jal func_001D1970
    sd v0, 0xEB8(s4)
    lw a0, 0x48C(s4)
    addiu a1, sp, 0x1FC
    addiu a2, sp, 0x1F8
    jal func_00167510
    addiu a3, zero, 0x4C
    beql v0, zero, L001D1060
    lwc1 $f4, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1FC(sp)
    lwc1 $f1, 0x1F8(sp)
    mul.s $f4, $f1, $f0
L001D1060:
    lwc1 $f1, -0x7DB0(gp)
    lui v0, 0x4000
    lwc1 $f2, -0x6D90(gp)
    lw a0, -0x5018(gp)
    mtc1 zero, $f0
    addiu a1, zero, 0x60
    mtc1 v0, $f3
    addiu a2, zero, 0x26
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    jal func_00552A30
    add.s $f20, $f0, $f4
    addiu a3, zero, 0x60
    daddu s0, v0, zero
    beqz s0, L001D114C
    sh a3, 0x4(v0)
    sw zero, 0x110(sp)
    addiu a1, sp, 0x1E4
    sw zero, 0x114(sp)
    sw zero, 0x118(sp)
    sw zero, 0x11C(sp)
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a2, sp, 0x1E0
    beql v0, zero, L001D10D8
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1E4(sp)
    lwc1 $f1, 0x1E0(sp)
    mul.s $f0, $f1, $f0
L001D10D8:
    sub.s $f1, $f0, $f20
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L001D10F0
    mov.s $f0, $f1
L001D10F0:
    swc1 $f0, 0x124(sp)
    sw zero, 0x120(sp)
    sw zero, 0x128(sp)
    addiu a1, sp, 0x1DC
    sw zero, 0x12C(sp)
    addiu a2, sp, 0x1D8
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x5F
    beql v0, zero, L001D112C
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1DC(sp)
    lwc1 $f1, 0x1D8(sp)
    mul.s $f1, $f1, $f0
L001D112C:
    lwc1 $f0, -0x7DB0(gp)
    daddu a0, s0, zero
    lwc1 $f13, -0x6D90(gp)
    addiu a1, sp, 0x110
    addiu a2, sp, 0x120
    jal hkpCylinderShape_Construct
    sub.s $f12, $f1, $f0
    daddu s0, v0, zero
L001D114C:
    sw s0, 0xDE4(s4)
    lwc1 $f1, -0x7DB0(gp)
    lwc1 $f2, -0x6D90(gp)
    lui v0, 0x4000
    mtc1 zero, $f0
    lw a0, -0x5018(gp)
    mtc1 v0, $f3
    addiu a1, zero, 0x60
    adda.s $f0, $f1
    addiu a2, zero, 0x26
    jal func_00552A30
    madd.s $f20, $f3, $f2
    addiu v1, zero, 0x60
    daddu s0, v0, zero
    beqz s0, L001D123C
    sh v1, 0x4(v0)
    sw zero, 0xF0(sp)
    addiu a1, sp, 0x1D4
    sw zero, 0xF4(sp)
    addiu a2, sp, 0x1D0
    sw zero, 0xF8(sp)
    sw zero, 0xFC(sp)
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x61
    beql v0, zero, L001D11C8
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1D4(sp)
    lwc1 $f1, 0x1D0(sp)
    mul.s $f0, $f1, $f0
L001D11C8:
    sub.s $f1, $f0, $f20
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L001D11E0
    mov.s $f0, $f1
L001D11E0:
    swc1 $f0, 0x104(sp)
    sw zero, 0x100(sp)
    sw zero, 0x108(sp)
    addiu a1, sp, 0x1CC
    sw zero, 0x10C(sp)
    addiu a2, sp, 0x1C8
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x5F
    beql v0, zero, L001D121C
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1CC(sp)
    lwc1 $f1, 0x1C8(sp)
    mul.s $f1, $f1, $f0
L001D121C:
    lwc1 $f0, -0x7DB0(gp)
    daddu a0, s0, zero
    lwc1 $f13, -0x6D90(gp)
    addiu a1, sp, 0xF0
    addiu a2, sp, 0x100
    jal hkpCylinderShape_Construct
    sub.s $f12, $f1, $f0
    daddu s0, v0, zero
L001D123C:
    sw s0, 0xDE8(s4)
    addiu a1, sp, 0x1F4
    lw a0, 0x48C(s4)
    addiu a2, sp, 0x1F0
    jal func_00167510
    addiu a3, zero, 0x4C
    beql v0, zero, L001D126C
    lwc1 $f4, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1F4(sp)
    lwc1 $f1, 0x1F0(sp)
    mul.s $f4, $f1, $f0
L001D126C:
    lwc1 $f1, -0x7DB0(gp)
    lui v0, 0x4000
    lwc1 $f2, -0x6D90(gp)
    lw a0, -0x5018(gp)
    mtc1 zero, $f0
    addiu a1, zero, 0x60
    mtc1 v0, $f3
    addiu a2, zero, 0x26
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    jal func_00552A30
    add.s $f20, $f0, $f4
    addiu a3, zero, 0x60
    daddu s0, v0, zero
    beqz s0, L001D135C
    sh a3, 0x4(v0)
    sw zero, 0xD0(sp)
    addiu a1, sp, 0x1C4
    sw zero, 0xD4(sp)
    sw zero, 0xD8(sp)
    sw zero, 0xDC(sp)
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a2, sp, 0x1C0
    beql v0, zero, L001D12E4
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1C4(sp)
    lwc1 $f1, 0x1C0(sp)
    mul.s $f0, $f1, $f0
L001D12E4:
    sub.s $f1, $f0, $f20
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L001D12FC
    mov.s $f0, $f1
L001D12FC:
    swc1 $f0, 0xE4(sp)
    sw zero, 0xE0(sp)
    sw zero, 0xE8(sp)
    addiu a1, sp, 0x1BC
    sw zero, 0xEC(sp)
    addiu a2, sp, 0x1B8
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x5F
    beql v0, zero, L001D1338
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x1BC(sp)
    lwc1 $f1, 0x1B8(sp)
    mul.s $f0, $f1, $f0
L001D1338:
    lwc1 $f1, -0x7DB0(gp)
    daddu a0, s0, zero
    lwc1 $f13, -0x6D90(gp)
    addiu a1, sp, 0xD0
    addiu a2, sp, 0xE0
    sub.s $f0, $f0, $f1
    jal hkpCylinderShape_Construct
    sub.s $f12, $f0, $f1
    daddu s0, v0, zero
L001D135C:
    addiu a0, sp, 0xC0
    jal func_001FE690
    sw s0, 0xDEC(s4)
    daddu s0, v0, zero
    addiu a0, sp, 0xB0
    addiu a1, zero, 0x13
    jal func_001FE9D0
    addiu a2, zero, 0x1A
    lw a0, -0x4FC4(gp)
    daddu a1, s0, zero
    jal func_001FEF90
    daddu a2, v0, zero
    sw v0, 0xE0(s4)
    addiu a0, zero, 0x1B0
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beql s0, zero, L001D13F0
    daddu a1, s0, zero
    addiu a0, sp, 0xA0
    jal func_00188FA0
    daddu a1, s4, zero
    addiu s1, zero, 0x1
    beqz s3, L001D13C4
    addiu t2, sp, 0xA0
    addiu s3, s3, 0x20
L001D13C4:
    lw a2, 0xDE4(s4)
    lui a3, 0x7C
    lui t0, 0x7C
    lw t1, 0xE0(s4)
    daddu a0, s0, zero
    daddu a1, s3, zero
    addiu a3, a3, 0x2DD0
    jal CCharacterProxy_Construct
    addiu t0, t0, 0x2DC0
    daddu s0, v0, zero
    daddu a1, s0, zero
L001D13F0:
    jal func_001D1740
    addiu a0, sp, 0x188
    addiu a0, sp, 0x188
    jal func_001D1710
    addiu a1, s4, 0xD8
    addiu a0, sp, 0x188
    jal func_0016D9A0
    addiu a1, zero, -0x1
    beql s1, zero, L001D1428
    lw a0, 0xD8(s4)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    lw a0, 0xD8(s4)
L001D1428:
    jal func_00213000
    lwc1 $f12, -0x7DB0(gp)
    jal func_000D6BD0
    addiu a0, zero, 0x18
    beql v0, zero, L001D1450
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal CSonicProxyListener_Construct
    daddu a1, s4, zero
    daddu a1, v0, zero
L001D1450:
    jal func_001D15E0
    addiu a0, sp, 0x180
    addiu a0, sp, 0x180
    jal func_001D15B0
    addiu a1, s4, 0x1070
    addiu a0, sp, 0x180
    jal func_001D0180
    addiu a1, zero, -0x1
    lw v0, 0x1070(s4)
    sw v0, 0x1B0(sp)
    lw v0, 0x1074(s4)
    beqz v0, L001D1494
    sw v0, 0x1B4(sp)
    lw v1, 0x1B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001D1494:
    lw a0, 0xD8(s4)
    jal func_00213030
    addiu a1, sp, 0x1B0
    lw s0, 0x1B4(sp)
    beqz s0, L001D14EC
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D14EC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D14EC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D14EC:
    lui a1, 0x7C
    addiu a0, sp, 0x1A0
    jal func_000DCC90
    addiu a1, a1, -0x37E8
    lw a0, 0xD8(s4)
    jal func_00201C40
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x1A0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_001E7450
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_0016DF60
    addiu a1, zero, 0x1
    jal func_001E5440
    daddu a0, s4, zero
    sw zero, 0xEC0(s4)
    lui a2, 0x7C
    sw zero, 0xEC4(s4)
    addiu a0, sp, 0x90
    addiu a1, s4, 0xED0
    addiu a2, a2, 0x2DD0
    jal func_000DB420
    sw zero, 0xEC8(s4)
    lui v0, 0x85
    lui a2, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0x9C(sp)
    addiu a1, s4, 0xEF0
    sw zero, 0xEE0(s4)
    addiu a2, a2, 0x2DD0
    sw zero, 0xEE4(s4)
    jal func_000DB420
    sw zero, 0xEE8(s4)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    ld ra, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x200
}
#pragma schedule on

