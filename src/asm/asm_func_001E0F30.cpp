/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0017E2C0(void);
extern "C" void func_0017F770(void);
extern "C" void func_001D1810(void);
extern "C" void func_001E12F0(void);
extern "C" void func_001ECFA0(void);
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
extern "C" asm void func_001E0F30(void) {
    addiu sp, sp, -0x160
    addiu a3, zero, 0xE7
    sd ra, 0x60(sp)
    addiu a1, sp, 0x15C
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
    addiu a2, sp, 0x158
    beql v0, zero, L001E0F8C
    lwc1 $f1, -0x5048(gp)
    jal func_00167660
    lw a0, 0x15C(sp)
    lwc1 $f1, 0x158(sp)
    mul.s $f1, $f1, $f0
L001E0F8C:
    lwc1 $f0, -0x7E84(gp)
    lw a0, 0x114(s2)
    addiu a1, sp, 0x154
    addiu a2, sp, 0x150
    addiu a3, zero, 0xE8
    jal func_00167510
    mul.s $f23, $f0, $f1
    beql v0, zero, L001E0FC0
    lwc1 $f22, -0x5048(gp)
    jal func_00167660
    lw a0, 0x154(sp)
    lwc1 $f1, 0x150(sp)
    mul.s $f22, $f1, $f0
L001E0FC0:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x14C
    addiu a2, sp, 0x148
    jal func_00167510
    addiu a3, zero, 0xE9
    beql v0, zero, L001E0FEC
    lwc1 $f21, -0x5048(gp)
    jal func_00167660
    lw a0, 0x14C(sp)
    lwc1 $f1, 0x148(sp)
    mul.s $f21, $f1, $f0
L001E0FEC:
    lw a0, 0x114(s2)
    addiu a1, sp, 0x144
    addiu a2, sp, 0x140
    jal func_00167510
    addiu a3, zero, 0xE6
    beql v0, zero, L001E1018
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x144(sp)
    lwc1 $f1, 0x140(sp)
    mul.s $f20, $f1, $f0
L001E1018:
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
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x90
    sw v0, 0x11C(sp)
    addiu a1, a1, -0x42A0
    addiu a2, a2, -0x4C30
    mul.s $f0, $f21, $f0
    addiu a3, zero, 0x10
    addiu t0, zero, 0x8
    swc1 $f1, 0x120(sp)
    swc1 $f0, 0x110(sp)
    mul.s $f1, $f20, $f1
    mul.s $f0, $f20, $f0
    swc1 $f1, 0x124(sp)
    swc1 $f0, 0x114(sp)
    swc1 $f22, 0x128(sp)
    jal __construct_array
    swc1 $f21, 0x118(sp)
    lwc1 $f1, 0x120(sp)
    addiu a0, sp, 0x138
    lwc1 $f2, 0x124(sp)
    addiu a1, sp, 0x90
    lwc1 $f0, 0x128(sp)
    neg.s $f3, $f1
    swc1 $f1, 0xA0(sp)
    swc1 $f1, 0xB0(sp)
    neg.s $f1, $f2
    swc1 $f1, 0x94(sp)
    swc1 $f1, 0xA4(sp)
    lwc1 $f1, 0x110(sp)
    swc1 $f2, 0xB4(sp)
    swc1 $f2, 0xC4(sp)
    lwc1 $f2, 0x114(sp)
    swc1 $f0, 0x98(sp)
    swc1 $f0, 0xA8(sp)
    swc1 $f0, 0xB8(sp)
    swc1 $f0, 0xC8(sp)
    lwc1 $f0, 0x118(sp)
    swc1 $f3, 0x90(sp)
    swc1 $f3, 0xC0(sp)
    neg.s $f3, $f1
    swc1 $f1, 0xE0(sp)
    swc1 $f1, 0xF0(sp)
    neg.s $f1, $f2
    swc1 $f3, 0xD0(sp)
    swc1 $f3, 0x100(sp)
    swc1 $f1, 0xD4(sp)
    swc1 $f1, 0xE4(sp)
    swc1 $f0, 0xD8(sp)
    swc1 $f0, 0xE8(sp)
    swc1 $f2, 0xF4(sp)
    swc1 $f2, 0x104(sp)
    swc1 $f0, 0xF8(sp)
    jal func_0023A2A0
    swc1 $f0, 0x108(sp)
    lw v0, 0x138(sp)
    sw v0, 0xD98(s2)
    lw s0, 0x13C(sp)
    lw v0, 0xD9C(s2)
    beql s0, v0, L001E11A4
    lw s0, 0x13C(sp)
    beql s0, zero, L001E1154
    lw s1, 0xD9C(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0xD9C(s2)
L001E1154:
    beql s1, zero, L001E11A0
    sw s0, 0xD9C(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001E119C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001E119C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001E119C:
    sw s0, 0xD9C(s2)
L001E11A0:
    lw s0, 0x13C(sp)
L001E11A4:
    beql s0, zero, L001E11F0
    addiu a0, zero, 0x8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E11EC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E11EC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001E11EC:
    addiu a0, zero, 0x8
L001E11F0:
    jal func_000D6BD0
    nop
    daddu s0, v0, zero
    beql s0, zero, L001E1270
    daddu a1, s0, zero
    lw s1, 0xD98(s2)
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu a0, s1, zero
    jal func_0023A590
    daddu s4, v0, zero
    daddu s3, v0, zero
    jal func_001FE690
    addiu a0, sp, 0x70
    daddu s1, v0, zero
    addiu a0, sp, 0x80
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x20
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
L001E1270:
    jal func_001D1810
    addiu a0, sp, 0x130
    addiu a0, sp, 0x130
    jal func_0017F770
    addiu a1, s2, 0xD90
    addiu a0, sp, 0x130
    jal func_0017E2C0
    addiu a1, zero, -0x1
    jal func_001E12F0
    daddu a0, s2, zero
    lui a1, 0xE
    addiu a0, sp, 0x90
    addiu a1, a1, -0x4C30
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
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

