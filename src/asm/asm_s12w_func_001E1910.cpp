/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0017E2C0(void);
extern "C" void func_0017F770(void);
extern "C" void func_001D1810(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8B20(void);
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
extern "C" asm void func_001E1910(void) {
    addiu sp, sp, -0x330
    addiu a3, zero, 0xFA
    sd ra, 0x60(sp)
    addiu a1, sp, 0x32C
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
    addiu a2, sp, 0x328
    beql v0, zero, L001E196C
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x32C(sp)
    lwc1 $f1, 0x328(sp)
    mul.s $f1, $f1, $f0
L001E196C:
    lwc1 $f0, -0x7E84(gp)
    lw a0, 0x114(s2)
    addiu a1, sp, 0x324
    addiu a2, sp, 0x320
    addiu a3, zero, 0xFB
    jal func_00167510
    mul.s $f23, $f0, $f1
    beql v0, zero, L001E19A0
    lwc1 $f22, -0x5048(gp)
    jal func_00167660
    lw a0, 0x324(sp)
    lwc1 $f1, 0x320(sp)
    mul.s $f22, $f1, $f0
L001E19A0:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x31C
    addiu a2, sp, 0x318
    jal func_00167510
    addiu a3, zero, 0xFC
    beql v0, zero, L001E19CC
    lwc1 $f21, -0x5048(gp)
    jal func_00167660
    lw a0, 0x31C(sp)
    lwc1 $f1, 0x318(sp)
    mul.s $f21, $f1, $f0
L001E19CC:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x314
    addiu a2, sp, 0x310
    jal func_00167510
    addiu a3, zero, 0xF9
    beql v0, zero, L001E19F8
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x314(sp)
    lwc1 $f1, 0x310(sp)
    mul.s $f20, $f1, $f0
L001E19F8:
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
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0x240
    sw v0, 0x2CC(sp)
    addiu a1, a1, -0x42A0
    addiu a2, a2, -0x4C30
    mul.s $f0, $f21, $f0
    addiu a3, zero, 0x10
    addiu t0, zero, 0x8
    swc1 $f1, 0x2D0(sp)
    swc1 $f0, 0x2C0(sp)
    mul.s $f1, $f20, $f1
    mul.s $f0, $f20, $f0
    swc1 $f1, 0x2D4(sp)
    swc1 $f0, 0x2C4(sp)
    swc1 $f22, 0x2D8(sp)
    jal __construct_array
    swc1 $f21, 0x2C8(sp)
    lwc1 $f1, 0x2D0(sp)
    addiu a0, sp, 0x2F0
    lwc1 $f2, 0x2D4(sp)
    addiu a1, sp, 0x240
    lwc1 $f0, 0x2D8(sp)
    neg.s $f3, $f1
    swc1 $f1, 0x250(sp)
    swc1 $f1, 0x260(sp)
    neg.s $f1, $f2
    swc1 $f1, 0x244(sp)
    swc1 $f1, 0x254(sp)
    lwc1 $f1, 0x2C0(sp)
    swc1 $f2, 0x264(sp)
    swc1 $f2, 0x274(sp)
    lwc1 $f2, 0x2C4(sp)
    swc1 $f0, 0x248(sp)
    swc1 $f0, 0x258(sp)
    swc1 $f0, 0x268(sp)
    swc1 $f0, 0x278(sp)
    lwc1 $f0, 0x2C8(sp)
    swc1 $f3, 0x240(sp)
    swc1 $f3, 0x270(sp)
    neg.s $f3, $f1
    swc1 $f1, 0x290(sp)
    swc1 $f1, 0x2A0(sp)
    neg.s $f1, $f2
    swc1 $f3, 0x280(sp)
    swc1 $f3, 0x2B0(sp)
    swc1 $f1, 0x284(sp)
    swc1 $f1, 0x294(sp)
    swc1 $f0, 0x288(sp)
    swc1 $f0, 0x298(sp)
    swc1 $f2, 0x2A4(sp)
    swc1 $f2, 0x2B4(sp)
    swc1 $f0, 0x2A8(sp)
    jal func_0023A2A0
    swc1 $f0, 0x2B8(sp)
    lw v0, 0x2F0(sp)
    sw v0, 0xDB8(s2)
    lw s0, 0x2F4(sp)
    lw v0, 0xDBC(s2)
    beql s0, v0, L001E1B84
    lw s0, 0x2F4(sp)
    beql s0, zero, L001E1B34
    lw s1, 0xDBC(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0xDBC(s2)
L001E1B34:
    beql s1, zero, L001E1B80
    sw s0, 0xDBC(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001E1B7C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001E1B7C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001E1B7C:
    sw s0, 0xDBC(s2)
L001E1B80:
    lw s0, 0x2F4(sp)
L001E1B84:
    beql s0, zero, L001E1BD0
    addiu a0, zero, 0x8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E1BCC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E1BCC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001E1BCC:
    addiu a0, zero, 0x8
L001E1BD0:
    jal func_000D6BD0
    nop
    daddu s0, v0, zero
    beql s0, zero, L001E1C50
    daddu a1, s0, zero
    lw s1, 0xDB8(s2)
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu a0, s1, zero
    jal func_0023A590
    daddu s4, v0, zero
    daddu s3, v0, zero
    jal func_001FE690
    addiu a0, sp, 0x1E0
    daddu s1, v0, zero
    addiu a0, sp, 0x1F0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x22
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
L001E1C50:
    jal func_001D1810
    addiu a0, sp, 0x2E8
    addiu a0, sp, 0x2E8
    jal func_0017F770
    addiu a1, s2, 0xDB0
    addiu a0, sp, 0x2E8
    jal func_0017E2C0
    addiu a1, zero, -0x1
    lw a0, 0x114(s2)
    addiu a1, sp, 0x30C
    addiu a2, sp, 0x308
    jal func_00167510
    addiu a3, zero, 0xFD
    beql v0, zero, L001E1C9C
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x30C(sp)
    lwc1 $f1, 0x308(sp)
    mul.s $f1, $f1, $f0
L001E1C9C:
    lwc1 $f0, -0x7E84(gp)
    lw a0, 0x114(s2)
    addiu a1, sp, 0x304
    addiu a2, sp, 0x300
    addiu a3, zero, 0xFE
    jal func_00167510
    mul.s $f22, $f0, $f1
    beql v0, zero, L001E1CD0
    lwc1 $f21, -0x5048(gp)
    jal func_00167660
    lw a0, 0x304(sp)
    lwc1 $f1, 0x300(sp)
    mul.s $f21, $f1, $f0
L001E1CD0:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x2FC
    addiu a2, sp, 0x2F8
    jal func_00167510
    addiu a3, zero, 0xFF
    beql v0, zero, L001E1CFC
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2FC(sp)
    lwc1 $f1, 0x2F8(sp)
    mul.s $f20, $f1, $f0
L001E1CFC:
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x1A0
    mov.s $f12, $f22
    sw v1, 0x1BC(sp)
    sw v1, 0x19C(sp)
    addiu a1, sp, 0x190
    sw v0, 0x1B4(sp)
    sw v0, 0x190(sp)
    sw zero, 0x1B0(sp)
    sw zero, 0x1B8(sp)
    sw zero, 0x194(sp)
    jal func_001F8B20
    sw zero, 0x198(sp)
    lwc1 $f12, -0x7E68(gp)
    addiu a0, sp, 0x1C0
    jal func_001F8B20
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1C0
    jal func_001F8840
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x200
    jal func_001F8A30
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    sw v0, 0x19C(sp)
    swc1 $f20, 0x104(sp)
    sw v0, 0x1BC(sp)
    swc1 $f21, 0x78(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x7C(sp)
    sw zero, 0x100(sp)
    sw zero, 0x108(sp)
    sw zero, 0x70(sp)
    jal func_001FA410
    sw zero, 0x74(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x200
    jal func_001FA500
    addiu a2, sp, 0x80
    addiu a0, sp, 0x110
    jal func_001FA410
    addiu a1, sp, 0x100
    addiu a0, sp, 0x150
    addiu a1, sp, 0x110
    jal func_001FA500
    addiu a2, sp, 0xC0
    addiu a0, s2, 0x1030
    jal func_001FA490
    addiu a1, sp, 0x150
    lui v0, 0x85
    lui a1, 0xE
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x240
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
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    jr ra
    addiu sp, sp, 0x330
}
#pragma schedule on

