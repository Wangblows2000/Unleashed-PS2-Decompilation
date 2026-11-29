/* ASM FALLBACK: inlined matrix/vector temporaries and bone-blend loop not reproduced in C */
#include "common.h"
extern "C" void func_001DA790(void);
extern "C" void func_001F93A0(void);
extern "C" void func_0024BDC0(void);
extern "C" void func_0025E560(void);
extern "C" void func_0025E570(void);
extern "C" void func_0025E580(void);
extern "C" void func_0025E5F0(void);
extern "C" void func_0025E610(void);
extern "C" void func_0025E7D0(void);
extern "C" void func_0025E800(void);
extern "C" void func_0025EAF0(void);
extern "C" void func_0025EB40(void);
extern "C" void func_00545E70(void);
#pragma schedule off
extern "C" asm void func_00279D60(void) {
    addiu sp, sp, -0x110
    addiu v1, zero, 0x2
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0xC(a0)
    bne a0, v1, L0027A044
    daddu s0, a1, zero
    jal func_0024BDC0
    daddu a0, a2, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x100
    jal func_001DA790
    addiu a2, s5, 0x20
    lw v0, 0x0(s5)
    daddu a2, zero, zero
    lw s4, 0x30(s0)
    lw a1, 0x0(v0)
    jal func_00545E70
    daddu a0, s4, zero
    lwc1 $f4, 0x8(v0)
    lui v1, 0x85
    lwc1 $f2, 0x108(sp)
    addiu v1, v1, -0x5D40
    lwc1 $f3, 0xC(v0)
    addiu a0, sp, 0xC0
    lwc1 $f5, 0x4(v0)
    lwc1 $f1, 0x104(sp)
    sub.s $f2, $f2, $f4
    swc1 $f4, 0xD8(sp)
    swc1 $f3, 0xDC(sp)
    lwc1 $f4, 0x10(v0)
    lwc1 $f3, 0x14(v0)
    lwc1 $f6, 0x0(v0)
    swc1 $f4, 0xE0(sp)
    swc1 $f3, 0xE4(sp)
    lwc1 $f0, 0x100(sp)
    lwc1 $f4, 0x1C(v0)
    lwc1 $f3, 0x20(v0)
    sub.s $f1, $f1, $f5
    swc1 $f5, 0xD4(sp)
    lwc1 $f5, 0x18(v0)
    swc1 $f4, 0xEC(sp)
    swc1 $f3, 0xF0(sp)
    swc1 $f5, 0xE8(sp)
    lwc1 $f5, 0x24(v0)
    lwc1 $f4, 0x28(v0)
    lwc1 $f3, 0x2C(v0)
    sub.s $f0, $f0, $f6
    sw v1, 0xCC(sp)
    swc1 $f6, 0xD0(sp)
    swc1 $f5, 0xF4(sp)
    swc1 $f4, 0xF8(sp)
    swc1 $f3, 0xFC(sp)
    swc1 $f0, 0xC0(sp)
    swc1 $f1, 0xC4(sp)
    jal func_001F93A0
    swc1 $f2, 0xC8(sp)
    lwc1 $f1, 0x14(s5)
    c.le.s $f0, $f1
    bc1t L0027A034
    nop
    sub.s $f0, $f0, $f1
    lui v1, 0x3F80
    daddu s3, zero, zero
    div.s $f2, $f0, $f1
    lwc1 $f3, 0x1C(s5)
    mtc1 v1, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    b L0027A024
    madd.s $f20, $f3, $f2
L00279EA0:
    sll s0, s3, 6
    daddu a0, s4, zero
    addiu a2, zero, 0x1
    addu v0, v0, s0
    lw s2, 0x0(v0)
    jal func_0025EB40
    daddu a1, s2, zero
    bnel v0, zero, L00279ED8
    addiu a0, s4, 0x10
    daddu a1, s2, zero
    jal func_0025E5F0
    addiu a0, s4, 0x4
    b L00279F68
    lwc1 $f0, 0x0(v0)
L00279ED8:
    jal func_0025E5F0
    daddu a1, s2, zero
    lw v1, 0x0(s4)
    daddu s1, v0, zero
    sll a0, s2, 1
    addiu v0, zero, -0x1
    lw v1, 0x4(v1)
    addu v1, v1, a0
    lh a1, 0x0(v1)
    beql a1, v0, L00279F34
    addiu a0, s4, 0x4
    jal func_0025EAF0
    daddu a0, s4, zero
    daddu s6, v0, zero
    addiu a0, s4, 0x4
    jal func_0025E5F0
    daddu a1, s2, zero
    daddu a0, v0, zero
    daddu a1, s6, zero
    jal func_0025E800
    daddu a2, s1, zero
    b L00279F4C
    daddu a0, s4, zero
L00279F34:
    jal func_0025E5F0
    daddu a1, s2, zero
    daddu a0, v0, zero
    jal func_0025E580
    daddu a1, s1, zero
    daddu a0, s4, zero
L00279F4C:
    daddu a1, s2, zero
    jal func_0025E7D0
    addiu a2, zero, 0x1
    daddu a1, s2, zero
    jal func_0025E5F0
    addiu a0, s4, 0x4
    lwc1 $f0, 0x0(v0)
L00279F68:
    daddu a0, s4, zero
    swc1 $f0, 0x90(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x94(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x98(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x9C(sp)
    lwc1 $f0, 0x10(v0)
    swc1 $f0, 0xA0(sp)
    lwc1 $f0, 0x14(v0)
    swc1 $f0, 0xA4(sp)
    lwc1 $f0, 0x18(v0)
    swc1 $f0, 0xA8(sp)
    lwc1 $f0, 0x1C(v0)
    swc1 $f0, 0xAC(sp)
    lwc1 $f0, 0x20(v0)
    swc1 $f0, 0xB0(sp)
    lwc1 $f0, 0x24(v0)
    swc1 $f0, 0xB4(sp)
    lwc1 $f0, 0x28(v0)
    swc1 $f0, 0xB8(sp)
    lwc1 $f0, 0x2C(v0)
    swc1 $f0, 0xBC(sp)
    lw v0, 0x0(s5)
    addu v0, v0, s0
    lwc1 $f0, 0x10(v0)
    mul.s $f0, $f20, $f0
    swc1 $f0, 0x90(sp)
    lw s0, 0x0(v0)
    jal func_0025E610
    daddu a1, s0, zero
    addiu a0, s4, 0x4
    jal func_0025E5F0
    daddu a1, s0, zero
    daddu a0, v0, zero
    jal func_0025E580
    addiu a1, sp, 0x90
    daddu a1, s0, zero
    addiu a0, s4, 0x1C
    jal func_0025E570
    addiu s0, zero, 0x2
    sb s0, 0x0(v0)
    addiu a0, s4, 0x28
    jal func_0025E560
    daddu a1, zero, zero
    addiu s3, s3, 0x1
L0027A024:
    lw v1, 0x10(s5)
    slt v1, s3, v1
    bnel v1, zero, L00279EA0
    lw v0, 0x0(s5)
L0027A034:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    sw v1, 0x10C(sp)
L0027A044:
    ld ra, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

