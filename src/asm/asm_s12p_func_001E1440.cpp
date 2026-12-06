/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0017E2C0(void);
extern "C" void func_0017F770(void);
extern "C" void func_001D1810(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001FA270(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00201EC0(void);
extern "C" void func_0023A2A0(void);
extern "C" void func_0023A590(void);
extern "C" void func_005396D0(void);
extern "C" void __construct_array(void);
extern "C" void func_0067B358(void);
#pragma schedule off
extern "C" asm void func_001E1440(void) {
    addiu sp, sp, -0x2E0
    addiu a3, zero, 0xEF
    sd ra, 0x60(sp)
    addiu a1, sp, 0x2DC
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0x114(a0)
    jal func_00167510
    addiu a2, sp, 0x2D8
    beql v0, zero, L001E149C
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2DC(sp)
    lwc1 $f1, 0x2D8(sp)
    mul.s $f1, $f1, $f0
L001E149C:
    lwc1 $f0, -0x7E84(gp)
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2D4
    addiu a2, sp, 0x2D0
    addiu a3, zero, 0xF0
    jal func_00167510
    mul.s $f23, $f0, $f1
    beql v0, zero, L001E14D0
    lwc1 $f22, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2D4(sp)
    lwc1 $f1, 0x2D0(sp)
    mul.s $f22, $f1, $f0
L001E14D0:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2CC
    addiu a2, sp, 0x2C8
    jal func_00167510
    addiu a3, zero, 0xF1
    beql v0, zero, L001E14FC
    lwc1 $f21, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2CC(sp)
    lwc1 $f1, 0x2C8(sp)
    mul.s $f21, $f1, $f0
L001E14FC:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2C4
    addiu a2, sp, 0x2C0
    jal func_00167510
    addiu a3, zero, 0xEE
    beql v0, zero, L001E1528
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2C4(sp)
    lwc1 $f1, 0x2C0(sp)
    mul.s $f20, $f1, $f0
L001E1528:
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f12, $f23, $f0
    nop
    nop
    jal func_0067B358
    nop
    mul.s $f1, $f22, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lui a1, 0xF
    lui a2, 0xE
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x1F0
    sw v0, 0x27C(sp)
    addiu a1, a1, -0x42A0
    addiu a2, a2, -0x4C30
    mul.s $f0, $f21, $f0
    addiu a3, zero, 0x10
    addiu t0, zero, 0x8
    swc1 $f1, 0x280(sp)
    swc1 $f0, 0x270(sp)
    mul.s $f1, $f20, $f1
    mul.s $f0, $f20, $f0
    swc1 $f1, 0x284(sp)
    swc1 $f0, 0x274(sp)
    swc1 $f22, 0x288(sp)
    jal __construct_array
    swc1 $f21, 0x278(sp)
    lwc1 $f1, 0x280(sp)
    addiu a0, sp, 0x2A0
    lwc1 $f2, 0x284(sp)
    addiu a1, sp, 0x1F0
    lwc1 $f0, 0x288(sp)
    neg.s $f3, $f1
    swc1 $f1, 0x200(sp)
    swc1 $f1, 0x210(sp)
    neg.s $f1, $f2
    swc1 $f1, 0x1F4(sp)
    swc1 $f1, 0x204(sp)
    lwc1 $f1, 0x270(sp)
    swc1 $f2, 0x214(sp)
    swc1 $f2, 0x224(sp)
    lwc1 $f2, 0x274(sp)
    swc1 $f0, 0x1F8(sp)
    swc1 $f0, 0x208(sp)
    swc1 $f0, 0x218(sp)
    swc1 $f0, 0x228(sp)
    lwc1 $f0, 0x278(sp)
    swc1 $f3, 0x1F0(sp)
    swc1 $f3, 0x220(sp)
    neg.s $f3, $f1
    swc1 $f1, 0x240(sp)
    swc1 $f1, 0x250(sp)
    neg.s $f1, $f2
    swc1 $f3, 0x230(sp)
    swc1 $f3, 0x260(sp)
    swc1 $f1, 0x234(sp)
    swc1 $f1, 0x244(sp)
    swc1 $f0, 0x238(sp)
    swc1 $f0, 0x248(sp)
    swc1 $f2, 0x254(sp)
    swc1 $f2, 0x264(sp)
    swc1 $f0, 0x258(sp)
    jal func_0023A2A0
    swc1 $f0, 0x268(sp)
    lw v0, 0x2A0(sp)
    sw v0, 0xDA8(s2)
    lw s0, 0x2A4(sp)
    lw v0, 0xDAC(s2)
    beql s0, v0, L001E16B4
    lw s0, 0x2A4(sp)
    beql s0, zero, L001E1664
    lw s1, 0xDAC(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0xDAC(s2)
L001E1664:
    beql s1, zero, L001E16B0
    sw s0, 0xDAC(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001E16AC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001E16AC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001E16AC:
    sw s0, 0xDAC(s2)
L001E16B0:
    lw s0, 0x2A4(sp)
L001E16B4:
    beql s0, zero, L001E1700
    addiu a0, zero, 0x8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E16FC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E16FC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001E16FC:
    addiu a0, zero, 0x8
L001E1700:
    jal func_000D6BD0
    nop
    daddu s0, v0, zero
    beql s0, zero, L001E1780
    daddu a1, s0, zero
    lw s1, 0xDA8(s2)
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu a0, s1, zero
    jal func_0023A590
    daddu s4, v0, zero
    daddu s3, v0, zero
    jal func_001FE690
    addiu a0, sp, 0x1D0
    daddu s1, v0, zero
    addiu a0, sp, 0x1E0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x21
    daddu a0, s1, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lui a3, 0x7C
    lui t0, 0x7C
    daddu a0, s0, zero
    daddu a1, s4, zero
    daddu a2, s3, zero
    addiu a3, a3, 0x2DD0
    addiu t0, t0, 0x2DC0
    jal func_00201EC0
    daddu t1, v0, zero
    daddu s0, v0, zero
    daddu a1, s0, zero
L001E1780:
    jal func_001D1810
    addiu a0, sp, 0x298
    addiu a0, sp, 0x298
    jal func_0017F770
    addiu a1, s2, 0xDA0
    addiu a0, sp, 0x298
    jal func_0017E2C0
    addiu a1, zero, -0x1
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2BC
    addiu a2, sp, 0x2B8
    jal func_00167510
    addiu a3, zero, 0xF2
    beql v0, zero, L001E17CC
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2BC(sp)
    lwc1 $f1, 0x2B8(sp)
    mul.s $f1, $f1, $f0
L001E17CC:
    lwc1 $f0, -0x7E84(gp)
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2B4
    addiu a2, sp, 0x2B0
    addiu a3, zero, 0xF3
    jal func_00167510
    mul.s $f21, $f0, $f1
    beql v0, zero, L001E1800
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2B4(sp)
    lwc1 $f1, 0x2B0(sp)
    mul.s $f20, $f1, $f0
L001E1800:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2AC
    addiu a2, sp, 0x2A8
    jal func_00167510
    addiu a3, zero, 0xF4
    beql v0, zero, L001E182C
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2AC(sp)
    lwc1 $f1, 0x2A8(sp)
    mul.s $f0, $f1, $f0
L001E182C:
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    swc1 $f0, 0x104(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x7C(sp)
    swc1 $f20, 0x78(sp)
    sw zero, 0x100(sp)
    sw zero, 0x108(sp)
    sw zero, 0x70(sp)
    jal func_001FA410
    sw zero, 0x74(sp)
    mov.s $f12, $f21
    jal func_001FA270
    addiu a0, sp, 0xC0
    addiu a0, sp, 0x110
    jal func_001FA410
    addiu a1, sp, 0x100
    addiu a0, sp, 0x150
    addiu a1, sp, 0x110
    jal func_001FA500
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x150
    jal func_001FA500
    addiu a2, sp, 0x80
    addiu a0, s2, 0xFC0
    jal func_001FA490
    addiu a1, sp, 0x190
    lui v0, 0x85
    lui a1, 0xE
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1F0
    sw v0, 0x7C(sp)
    addiu a1, a1, -0x4C30
    sw v0, 0x10C(sp)
    addiu a2, zero, 0x10
    jal func_005396D0
    addiu a3, zero, 0x8
    lui v1, 0x85
    ld ra, 0x60(sp)
    addiu v1, v1, -0x5D40
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s2, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x28C(sp)
    jr ra
    addiu sp, sp, 0x2E0
}
#pragma schedule on

