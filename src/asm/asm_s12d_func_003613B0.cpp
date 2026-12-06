/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F92E0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FF1D0(void);
extern "C" void func_00212E80(void);
#pragma schedule off
extern "C" asm void func_003613B0(void) {
    addiu sp, sp, -0x170
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a3, zero
    sq s0, 0x10(sp)
    daddu s1, t0, zero
    swc1 $f22, 0x8(sp)
    sw a2, 0xCC(sp)
    swc1 $f21, 0x4(sp)
    beqz s3, L00361410
    swc1 $f20, 0x0(sp)
    sw zero, 0x0(s3)
    sw zero, 0x4(s3)
    sw zero, 0x8(s3)
L00361410:
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x10C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x11C(sp)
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
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x16C(sp)
    sw zero, 0x0(s2)
    daddu a0, s4, zero
    daddu s0, zero, zero
    jal func_00212E80
    sw zero, 0x0(s1)
    lw v0, 0x4(v0)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    beqz v0, L003616A0
    nop
    jal func_00212E80
    daddu a0, s4, zero
    lw fp, 0x4(v0)
    b L00361694
    daddu s6, zero, zero
L003614F4:
    jal func_00212E80
    daddu a0, s4, zero
    sll v1, s6, 1
    lw v0, 0x0(v0)
    addu v1, v1, s6
    sll s7, v1, 4
    addu v0, v0, s7
    lw v0, 0x28(v0)
    beql v0, zero, L00361694
    addiu s6, s6, 0x1
    jal func_00212E80
    daddu a0, s4, zero
    lw v0, 0x0(v0)
    addu v0, v0, s7
    lw v0, 0x28(v0)
    lw a1, 0x1C(v0)
    jal func_001FF1D0
    lw a0, -0x4FC4(gp)
    andi v0, v0, 0xFF
    daddu a0, s4, zero
    jal func_00212E80
    sq v0, 0xB0(sp)
    lw v0, 0x0(v0)
    addu v0, v0, s7
    lwc1 $f20, 0x10(v0)
    lwc1 $f21, 0x14(v0)
    lwc1 $f22, 0x18(v0)
    jal func_00212E80
    daddu a0, s4, zero
    lq v0, 0xB0(sp)
    bnel v0, zero, L00361620
    lwc1 $f0, -0x7B34(gp)
    lwc1 $f0, -0x7EFC(gp)
    c.le.s $f21, $f0
    bc1f L00361590
    nop
    addiu s5, zero, 0x1
    bnel fp, s5, L003615F4
    sll v0, s0, 4
L00361590:
    beql s3, zero, L003615BC
    lw a0, 0x0(s1)
    lwc1 $f0, -0x75BC(gp)
    lui v0, 0xC244
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    sw zero, 0x0(s3)
    swc1 $f0, 0x4(s3)
    sw zero, 0x8(s3)
    lw a0, 0x0(s1)
L003615BC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    daddu v0, zero, zero
    addiu a0, a0, 0x1
    sw a0, 0x0(s1)
    sw v1, 0x16C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x10C(sp)
    b L00361760
    sw v1, 0xFC(sp)
L003615F4:
    addu v0, v0, sp
    addiu a0, v0, 0xF0
    swc1 $f20, 0x0(a0)
    sw zero, 0x4(a0)
    jal Vec3_Normalize
    swc1 $f22, 0x8(a0)
    lw v0, 0x0(s2)
    addiu s0, s0, 0x1
    addiu v0, v0, 0x1
    b L00361690
    sw v0, 0x0(s2)
L00361620:
    c.lt.s $f0, $f21
    bc1f L00361670
    nop
    lwc1 $f0, -0x7D08(gp)
    c.lt.s $f21, $f0
    bc1f L00361670
    nop
    sll v0, s0, 4
    addiu s5, zero, 0x1
    addu v0, v0, sp
    addiu a0, v0, 0xF0
    swc1 $f20, 0x0(a0)
    sw zero, 0x4(a0)
    jal Vec3_Normalize
    swc1 $f22, 0x8(a0)
    lw v0, 0x0(s2)
    addiu s0, s0, 0x1
    addiu v0, v0, 0x1
    b L00361690
    sw v0, 0x0(s2)
L00361670:
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1t L00361690
    nop
    lw v0, 0x0(s1)
    addiu v0, v0, 0x1
    sw v0, 0x0(s1)
L00361690:
    addiu s6, s6, 0x1
L00361694:
    slt v0, s6, fp
    bnez v0, L003614F4
    nop
L003616A0:
    blez s0, L00361734
    nop
    lui v0, 0x85
    sw zero, 0xE0(sp)
    addiu v0, v0, -0x5D40
    daddu s1, zero, zero
    sw v0, 0xEC(sp)
    sw zero, 0xE4(sp)
    b L003616DC
    sw zero, 0xE8(sp)
L003616C8:
    addiu a0, sp, 0xE0
    addu v0, v0, sp
    jal func_001F92E0
    addiu a1, v0, 0xF0
    addiu s1, s1, 0x1
L003616DC:
    slt v0, s1, s0
    bnel v0, zero, L003616C8
    sll v0, s1, 4
    jal Vec3_Normalize
    addiu a0, sp, 0xE0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L00361710
    lw a1, 0xCC(sp)
    b L00361728
    daddu s5, zero, zero
L00361710:
    addiu a0, sp, 0xD0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
L00361728:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
L00361734:
    lui v1, 0x85
    daddu v0, s5, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x10C(sp)
    sw v1, 0xFC(sp)
L00361760:
    ld ra, 0xA0(sp)
    lwc1 $f22, 0x8(sp)
    lq fp, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

