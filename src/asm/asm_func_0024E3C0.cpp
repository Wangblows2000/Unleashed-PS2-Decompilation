/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F94C0(void);
extern "C" void func_00251620(void);
extern "C" void func_002F3740(void);
#pragma schedule off
extern "C" asm void func_0024E3C0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw a0, 0x10(a1)
    jal func_002F3740
    lw a1, 0x2644(s2)
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu s0, zero, 0x1
    jal func_001F94C0
    sw v0, 0x4C(sp)
    sw zero, 0x5C(sp)
    daddu a0, s2, zero
    lw a1, 0x0(s1)
    addiu a2, sp, 0x40
    jal func_00251620
    addiu a3, sp, 0x5C
    lw v1, 0x5C(sp)
    addiu v0, zero, 0xD
    bnel v1, v0, L0024E45C
    addiu v0, zero, 0xA
    lw v0, 0x10(s1)
    daddu v1, s0, zero
    daddu s0, zero, zero
    sw v1, 0x4(v0)
    lwc1 $f0, 0x141C(s2)
    lw v0, 0x10(s1)
    sb v1, 0x11(v0)
    cvt.s.w $f2, $f0
    lw v0, 0x10(s1)
    sb v1, 0x12(v0)
    lw v0, 0x10(s1)
    b L0024E5CC
    sb v1, 0x10(v0)
L0024E45C:
    bnel v1, v0, L0024E498
    addiu v0, zero, 0x9
    lw v1, 0x10(s1)
    daddu a0, s0, zero
    lui v0, 0x3F80
    daddu s0, zero, zero
    mtc1 v0, $f2
    sw a0, 0x4(v1)
    lw v0, 0x10(s1)
    sb zero, 0x11(v0)
    lw v0, 0x10(s1)
    sb a0, 0x12(v0)
    lw v0, 0x10(s1)
    b L0024E5CC
    sb a0, 0x15(v0)
L0024E498:
    bnel v1, v0, L0024E4C4
    addiu v0, zero, 0xF
    lw v0, 0x10(s1)
    daddu v1, s0, zero
    daddu s0, zero, zero
    sw v1, 0x4(v0)
    lwc1 $f0, 0x1418(s2)
    lw v0, 0x10(s1)
    cvt.s.w $f2, $f0
    b L0024E5CC
    sb v1, 0x11(v0)
L0024E4C4:
    bnel v1, v0, L0024E528
    lw v0, 0x2650(s2)
    lw v1, 0x10(s1)
    daddu a0, s0, zero
    lui v0, 0x4120
    mtc1 v0, $f2
    sw a0, 0x4(v1)
    lw v0, 0x430(s2)
    beql v0, zero, L0024E4F0
    daddu v1, zero, zero
    lh v1, 0x0(v0)
L0024E4F0:
    addiu v0, zero, 0x50
    bnel v1, v0, L0024E508
    lw v0, 0x10(s1)
    lui v0, 0x41A0
    mtc1 v0, $f2
    lw v0, 0x10(s1)
L0024E508:
    addiu v1, zero, 0x1
    daddu s0, zero, zero
    sb zero, 0x11(v0)
    lw v0, 0x10(s1)
    sb v1, 0x12(v0)
    lw v0, 0x10(s1)
    b L0024E5CC
    sb zero, 0x15(v0)
L0024E528:
    beql v0, zero, L0024E5B8
    lw v0, 0x10(s1)
    lh a0, 0x12(v0)
    lw v1, 0x10(s1)
    daddu v0, s0, zero
    sw a0, 0x4(v1)
    lbu v1, 0x395(s2)
    bnel v1, v0, L0024E56C
    lb v0, 0x2F11(s2)
    lw v1, 0xF84(s2)
    lw v0, 0x0(s1)
    beq v1, v0, L0024E568
    nop
    lwc1 $f0, 0x140C(s2)
    b L0024E588
    cvt.s.w $f2, $f0
L0024E568:
    lb v0, 0x2F11(s2)
L0024E56C:
    lw v1, 0x2650(s2)
    sll v0, v0, 1
    addu v0, v0, v1
    lh v0, 0x2(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f2, $f0
L0024E588:
    lbu v0, 0x2720(s2)
    beql v0, zero, L0024E5B0
    lw v0, 0x10(s1)
    lwc1 $f1, 0x13AC(s2)
    lui v0, 0x4120
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    div.s $f2, $f1, $f0
    lw v0, 0x10(s1)
L0024E5B0:
    b L0024E5CC
    sb zero, 0x11(v0)
L0024E5B8:
    sw zero, 0x4(v0)
    lwc1 $f0, 0x141C(s2)
    lw v0, 0x10(s1)
    cvt.s.w $f2, $f0
    sb zero, 0x11(v0)
L0024E5CC:
    lbu v0, 0x2661(s2)
    lui v1, 0x3F80
    mtc1 v1, $f1
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    bnel v0, zero, L0024E5F4
    lb v0, 0x33B4(s2)
    lw v0, 0x560(s2)
    lwc1 $f1, 0x628(v0)
    lb v0, 0x33B4(s2)
L0024E5F4:
    lui v1, 0x3F80
    mtc1 v1, $f0
    slt v0, zero, v0
    beql v0, zero, L0024E610
    addiu v0, zero, 0x1
    lwc1 $f0, 0x33B8(s2)
    addiu v0, zero, 0x1
L0024E610:
    bnel s0, v0, L0024E634
    cvt.w.s $f0, $f2
    mul.s $f0, $f1, $f0
    lw v0, 0x10(s1)
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L0024E644
    sw v1, 0x8(v0)
L0024E634:
    lw v0, 0x10(s1)
    mfc1 v1, $f0
    nop
    sw v1, 0x8(v0)
L0024E644:
    lb a0, 0x33B4(s2)
    addiu v0, zero, 0x1C
    lw v1, 0x10(s1)
    sb a0, 0x16(v1)
    lw a0, 0x2648(s2)
    lw v1, 0x10(s1)
    sw a0, 0xC(v1)
    lb a0, 0x265C(s2)
    lw v1, 0x10(s1)
    sb a0, 0x10(v1)
    lb v1, 0x39B(s2)
    beql v1, v0, L0024E710
    lw v0, 0x10(s1)
    addiu v0, zero, 0x2A
    beql v1, v0, L0024E704
    lw v0, 0x10(s1)
    addiu v0, zero, 0x29
    beq v1, v0, L0024E700
    nop
    addiu v0, zero, 0x28
    beq v1, v0, L0024E700
    nop
    addiu v0, zero, 0x27
    beq v1, v0, L0024E700
    nop
    addiu v0, zero, 0x25
    beql v1, v0, L0024E6F4
    lw v0, 0x10(s1)
    addiu v0, zero, 0x24
    beq v1, v0, L0024E6F0
    nop
    addiu v0, zero, 0xF
    beql v1, v0, L0024E6E4
    lw v0, 0x10(s1)
    addiu v0, zero, 0xB
    beq v1, v0, L0024E6E0
    nop
    b L0024E71C
    lb v0, 0x2660(s2)
L0024E6E0:
    lw v0, 0x10(s1)
L0024E6E4:
    addiu v1, zero, 0x3
    b L0024E718
    sb v1, 0x12(v0)
L0024E6F0:
    lw v0, 0x10(s1)
L0024E6F4:
    addiu v1, zero, 0x4
    b L0024E718
    sb v1, 0x12(v0)
L0024E700:
    lw v0, 0x10(s1)
L0024E704:
    addiu v1, zero, 0x5
    b L0024E718
    sb v1, 0x12(v0)
L0024E710:
    addiu v1, zero, 0x2
    sb v1, 0x12(v0)
L0024E718:
    lb v0, 0x2660(s2)
L0024E71C:
    addiu v1, zero, 0x1
    bnel v0, v1, L0024E74C
    lw v0, 0x10(s1)
    lw v0, 0x10(s1)
    sb v1, 0x14(v0)
    lw v1, 0x2664(s2)
    lw v0, 0x10(s1)
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x18(v0)
    lwc1 $f0, 0x4(v1)
    b L0024E750
    swc1 $f0, 0x1C(v0)
L0024E74C:
    sb zero, 0x14(v0)
L0024E750:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

