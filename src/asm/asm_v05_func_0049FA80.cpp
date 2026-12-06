/* ASM FALLBACK: C attempts did not reproduce the original (register allocation and stack layout) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0017E2C0(void);
extern "C" void func_0017F770(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001FA450(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00201EC0(void);
extern "C" void func_0023A2A0(void);
extern "C" void func_0023A590(void);
extern "C" void func_0049FD90(void);
extern "C" void func_005396D0(void);
extern "C" void __construct_array(void);
extern "C" void func_0067B358(void);
#pragma schedule off
extern "C" asm void func_0049FA80(void) {
    addiu sp, sp, -0x170
    sd ra, 0x50(sp)
    lwc1 $f12, -0x7AF0(gp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_0067B358
    sq s0, 0x0(sp)
    lui v0, 0x3F80
    lui v1, 0x85
    mtc1 v0, $f1
    addiu v1, v1, -0x5D40
    mul.s $f1, $f1, $f0
    sw v0, 0x158(sp)
    lui v0, 0x447A
    lui a1, 0xF
    lui a2, 0xE
    sw v1, 0x15C(sp)
    sw v1, 0x14C(sp)
    addiu a0, sp, 0xC0
    lui v1, 0x3FC0
    sw v0, 0x148(sp)
    mtc1 v1, $f2
    addiu a1, a1, -0x42A0
    swc1 $f1, 0x150(sp)
    addiu a2, a2, -0x4C30
    mul.s $f1, $f2, $f1
    addiu a3, zero, 0x10
    addiu t0, zero, 0x8
    swc1 $f1, 0x154(sp)
    mtc1 v0, $f1
    nop
    mul.s $f1, $f1, $f0
    mul.s $f0, $f2, $f1
    swc1 $f1, 0x140(sp)
    jal __construct_array
    swc1 $f0, 0x144(sp)
    lwc1 $f1, 0x150(sp)
    addiu a0, sp, 0x168
    lwc1 $f2, 0x154(sp)
    addiu a1, sp, 0xC0
    lwc1 $f0, 0x158(sp)
    neg.s $f3, $f1
    swc1 $f1, 0xD0(sp)
    swc1 $f1, 0xE0(sp)
    neg.s $f1, $f2
    swc1 $f1, 0xC4(sp)
    swc1 $f1, 0xD4(sp)
    lwc1 $f1, 0x140(sp)
    swc1 $f2, 0xE4(sp)
    swc1 $f2, 0xF4(sp)
    lwc1 $f2, 0x144(sp)
    swc1 $f0, 0xC8(sp)
    swc1 $f0, 0xD8(sp)
    swc1 $f0, 0xE8(sp)
    swc1 $f0, 0xF8(sp)
    lwc1 $f0, 0x148(sp)
    swc1 $f3, 0xC0(sp)
    swc1 $f3, 0xF0(sp)
    neg.s $f3, $f1
    swc1 $f1, 0x110(sp)
    swc1 $f1, 0x120(sp)
    neg.s $f1, $f2
    swc1 $f3, 0x100(sp)
    swc1 $f3, 0x130(sp)
    swc1 $f1, 0x104(sp)
    swc1 $f1, 0x114(sp)
    swc1 $f0, 0x108(sp)
    swc1 $f0, 0x118(sp)
    swc1 $f2, 0x124(sp)
    swc1 $f2, 0x134(sp)
    swc1 $f0, 0x128(sp)
    jal func_0023A2A0
    swc1 $f0, 0x138(sp)
    lw v0, 0x168(sp)
    sw v0, 0x147C(s2)
    lw s0, 0x16C(sp)
    lw v0, 0x1480(s2)
    beql s0, v0, L0049FC30
    lw s0, 0x16C(sp)
    beql s0, zero, L0049FBE0
    lw s1, 0x1480(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0x1480(s2)
L0049FBE0:
    beql s1, zero, L0049FC2C
    sw s0, 0x1480(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0049FC28
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0049FC28
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0049FC28:
    sw s0, 0x1480(s2)
L0049FC2C:
    lw s0, 0x16C(sp)
L0049FC30:
    beql s0, zero, L0049FC7C
    addiu a0, zero, 0x8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0049FC78
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0049FC78
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0049FC78:
    addiu a0, zero, 0x8
L0049FC7C:
    jal func_000D6BD0
    nop
    daddu s0, v0, zero
    beql s0, zero, L0049FCFC
    daddu a1, s0, zero
    lw s1, 0x147C(s2)
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu a0, s1, zero
    jal func_0023A590
    daddu s4, v0, zero
    daddu s3, v0, zero
    jal func_001FE690
    addiu a0, sp, 0xA0
    daddu s1, v0, zero
    addiu a0, sp, 0xB0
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
L0049FCFC:
    jal func_0049FD90
    addiu a0, sp, 0x160
    addiu a0, sp, 0x160
    jal func_0017F770
    addiu a1, s2, 0x1474
    addiu a0, sp, 0x160
    jal func_0017E2C0
    addiu a1, zero, -0x1
    lwc1 $f13, -0x7DBC(gp)
    addiu a0, sp, 0x60
    mtc1 zero, $f12
    jal func_001FA450
    mov.s $f14, $f12
    addiu a0, s2, 0x1490
    jal func_001FA490
    addiu a1, sp, 0x60
    lui a1, 0xE
    addiu a0, sp, 0xC0
    addiu a1, a1, -0x4C30
    addiu a2, zero, 0x10
    jal func_005396D0
    addiu a3, zero, 0x8
    lui v1, 0x85
    ld ra, 0x50(sp)
    addiu v1, v1, -0x5D40
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

