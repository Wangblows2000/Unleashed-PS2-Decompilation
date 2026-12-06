/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000FEA60(void);
extern "C" void func_0010BB70(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00194480(void);
extern "C" void func_00194770(void);
extern "C" void func_001ECFB0(void);
extern "C" void func_001EF1E0(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA490(void);
extern "C" void CAabbAndCastUnit_Destruct(void);
extern "C" void CShapeCollision_Construct(void);
extern "C" void func_001FD8A0(void);
extern "C" void func_001FE260(void);
extern "C" void func_001FE690(void);
extern "C" void func_001FE9D0(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00201C00(void);
#pragma schedule off
extern "C" asm void func_0024F860(void) {
    addiu sp, sp, -0x1E0
    lui v0, 0x85
    sd ra, 0x30(sp)
    addiu v0, v0, -0x5D40
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    sw v0, 0x1BC(sp)
    jal func_001F94C0
    addiu a0, sp, 0x1B0
    jal func_001EF220
    daddu a0, s1, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x1A0
    jal func_000ED2F0
    addiu a1, s0, 0x10
    jal func_001F93B0
    addiu a0, sp, 0x1A0
    lwc1 $f1, -0x7EC8(gp)
    c.lt.s $f0, $f1
    bc1fl L0024F8E0
    addiu a0, sp, 0xB0
    addiu a2, s0, 0x10
    addiu a0, sp, 0xC0
    jal func_000DB420
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0024FB48
    sw v0, 0xCC(sp)
L0024F8E0:
    jal func_001FE690
    nop
    daddu s2, v0, zero
    addiu a0, sp, 0xA0
    addiu a1, zero, 0xB
    jal func_001FE9D0
    addiu a2, zero, 0x1B
    daddu a0, s2, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a1, 0x374(s1)
    daddu a2, v0, zero
    jal CShapeCollision_Construct
    addiu a0, sp, 0x150
    lw a0, -0x5028(gp)
    jal func_001ECFB0
    addiu a1, sp, 0x150
    lui a1, 0x7C
    addiu a0, sp, 0x150
    jal func_001FE260
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x1C8
    addiu a1, sp, 0x1D8
    jal func_00194770
    addiu a2, sp, 0x1D4
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x12C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    lui v0, 0x3F80
    daddu a0, s1, zero
    sw v0, 0x144(sp)
    lui v0, 0x85
    sw zero, 0x110(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x114(sp)
    sw v0, 0x11C(sp)
    jal func_001EF220
    sw zero, 0x118(sp)
    daddu a2, v0, zero
    addiu a0, sp, 0x150
    addiu a1, sp, 0x1C8
    addiu a3, s0, 0x10
    jal func_001FD8A0
    addiu t0, zero, 0x1
    lw v0, 0x1C8(sp)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnel v0, zero, L0024FAD0
    addiu a2, s0, 0x10
    lw v0, 0x1D0(sp)
    b L0024FA70
    sw v0, 0x1DC(sp)
L0024F9CC:
    beql s2, zero, L0024FA68
    addiu a0, sp, 0x1DC
    jal func_00201C00
    daddu a0, s2, zero
    beql v0, zero, L0024FA04
    lw v0, 0x1DC(sp)
    daddu a0, s2, zero
    jal func_00201C00
    lw s2, 0x0(s0)
    jal func_0010BB70
    daddu a0, v0, zero
    beq v0, s2, L0024FA64
    nop
    lw v0, 0x1DC(sp)
L0024FA04:
    addiu a1, sp, 0x1A0
    jal func_001F96E0
    addiu a0, v0, 0x10
    lwc1 $f1, -0x7BB4(gp)
    c.lt.s $f0, $f1
    bc1f L0024FA64
    nop
    lw v1, 0x1DC(sp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x1A0
    lwc1 $f1, 0x34(v1)
    jal func_0016F6E0
    sub.s $f12, $f0, $f1
    addiu a0, sp, 0x80
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    b L0024FA80
    sw v0, 0x9C(sp)
L0024FA64:
    addiu a0, sp, 0x1DC
L0024FA68:
    jal func_000FEA60
    nop
L0024FA70:
    lw v1, 0x1DC(sp)
    addiu v0, sp, 0x1CC
    bnel v1, v0, L0024F9CC
    lw s2, 0x30(v1)
L0024FA80:
    jal func_001EF220
    daddu a0, s1, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x70
    jal func_000ED300
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x60
    addiu a1, sp, 0x70
    jal func_000ED2F0
    addiu a2, sp, 0x110
    addiu a0, sp, 0x50
    addiu a1, sp, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    b L0024FAE8
    sw v0, 0x7C(sp)
L0024FAD0:
    addiu a0, sp, 0x40
    jal func_000DB420
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
L0024FAE8:
    lwc1 $f1, 0x1B4(sp)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0024FB10
    lw a1, 0x1CC(sp)
    lwc1 $f0, -0x7EE4(gp)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x1B4(sp)
    lw a1, 0x1CC(sp)
L0024FB10:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x13C(sp)
    beqz a1, L0024FB30
    sw v0, 0x12C(sp)
    jal func_00194480
    addiu a0, sp, 0x1C8
L0024FB30:
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x51A0
    daddu a1, zero, zero
    jal CAabbAndCastUnit_Destruct
    sw v0, 0x150(sp)
L0024FB48:
    daddu a0, s1, zero
    jal func_001EF1E0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0xD0
    jal func_001FA490
    addiu a1, s1, 0x80
    addiu a0, sp, 0xD0
    jal func_001F9D70
    addiu a1, sp, 0x1B0
    addiu a0, s1, 0x80
    jal func_001FA490
    addiu a1, sp, 0xD0
    addiu v0, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v0, 0x33F8(s1)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

