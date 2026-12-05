/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F12D0(void);
extern "C" void func_00201C00(void);
extern "C" void func_0020FF60(void);
extern "C" void func_00210000(void);
extern "C" void func_00212940(void);
extern "C" void func_0054F860(void);
extern "C" void func_005F4430(void);
#pragma schedule off
extern "C" asm void func_002125B0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, zero, zero
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw s6, 0xD4(a0)
    b L002128F4
    mov.s $f23, $f12
L002125FC:
    lw v0, 0xD0(s4)
    addu v1, v1, s2
    sll s0, v1, 4
    addu v0, v0, s0
    lw v1, 0x28(v0)
    lb v0, 0x10(v1)
    addu s1, v1, v0
    jal func_005F4430
    daddu a0, s1, zero
    lw a1, 0x78(s1)
    daddu a2, zero, zero
    b L0021264C
    addiu v1, zero, 0x1300
L00212630:
    sll a0, a2, 4
    addu v0, v0, a0
    lw v0, 0x0(v0)
    bnel v0, v1, L0021264C
    addiu a2, a2, 0x1
    b L0021265C
    addiu v0, zero, 0x1
L0021264C:
    slt v0, a2, a1
    bnel v0, zero, L00212630
    lw v0, 0x74(s1)
    daddu v0, zero, zero
L0021265C:
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    beql v0, zero, L00212704
    lw v0, 0xD0(s4)
    jal func_005F4430
    daddu a0, s1, zero
    lw a1, 0x78(s1)
    daddu a2, zero, zero
    b L002126A4
    addiu v1, zero, 0x1300
L00212684:
    sll a0, a2, 4
    addu a0, v0, a0
    lw v0, 0x0(a0)
    bnel v0, v1, L002126A4
    addiu a2, a2, 0x1
    ld v0, 0x8(a0)
    b L002126B4
    sd v0, 0x100(sp)
L002126A4:
    slt v0, a2, a1
    bnel v0, zero, L00212684
    lw v0, 0x74(s1)
    sd zero, 0x100(sp)
L002126B4:
    lw v0, 0xB4(s4)
    lw s5, 0x100(sp)
    b L002126F8
    addiu s1, v0, -0x1
L002126C4:
    sll v1, s1, 3
    addu v0, v0, v1
    lw a0, 0x0(v0)
    beql a0, zero, L002126F8
    addiu s1, s1, -0x1
    lw t9, 0x0(a0)
    daddu a1, s4, zero
    lw v0, 0xD0(s4)
    daddu a2, s5, zero
    lw t9, 0x18(t9)
    jalr ra, t9
    addu a3, v0, s0
    addiu s1, s1, -0x1
L002126F8:
    bgezl s1, L002126C4
    lw v0, 0xB8(s4)
    lw v0, 0xD0(s4)
L00212704:
    daddu a0, s4, zero
    mov.s $f12, $f23
    addu a3, v0, s0
    lw a2, 0x28(a3)
    jal func_00212940
    daddu a1, s3, zero
    lw a0, 0xD0(s4)
    addiu v1, zero, 0x1
    addu a2, a0, s0
    lw a1, 0x28(a2)
    lb a0, 0x18(a1)
    bnel a0, v1, L00212740
    daddu s1, zero, zero
    lb v1, 0x10(a1)
    addu s1, a1, v1
L00212740:
    beql s1, zero, L002128F4
    addiu s2, s2, 0x1
    lbu a0, 0xD8(s1)
    xori v1, a0, 0x7
    sltiu v1, v1, 0x1
    bnez v1, L00212770
    daddiu a1, zero, 0x1
    xori v1, a0, 0x6
    sltiu v1, v1, 0x1
    bnel v1, zero, L00212774
    dsll32 v1, a1, 24
    daddu a1, zero, zero
L00212770:
    dsll32 v1, a1, 24
L00212774:
    dsra32 v1, v1, 24
    bnez v1, L002128F0
    nop
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0xF0(sp)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0xF4(sp)
    lwc1 $f0, 0x8(a2)
    swc1 $f0, 0xF8(sp)
    lwc1 $f0, 0xC(a2)
    swc1 $f0, 0xFC(sp)
    lw v0, 0xD0(s4)
    addu v0, v0, s0
    lwc1 $f0, 0x1C(v0)
    swc1 $f0, 0xFC(sp)
    lwc1 $f20, 0x10(v0)
    lwc1 $f21, 0x14(v0)
    lwc1 $f22, 0x18(v0)
    jal func_00210000
    daddu a0, s1, zero
    daddu a0, v0, zero
    addiu a1, sp, 0xF0
    jal func_0020FF60
    addiu a2, sp, 0xE0
    lwc1 $f4, 0x110(s4)
    lwc1 $f0, 0xE0(sp)
    lwc1 $f5, 0xE4(sp)
    lwc1 $f2, 0xE8(sp)
    sub.s $f7, $f0, $f4
    swc1 $f7, 0xE0(sp)
    lwc1 $f6, 0x114(s4)
    lwc1 $f1, -0x7E50(gp)
    lwc1 $f4, 0xEC(sp)
    sub.s $f5, $f5, $f6
    mula.s $f5, $f21
    swc1 $f5, 0xE4(sp)
    lwc1 $f5, 0x118(s4)
    madda.s $f7, $f20
    lwc1 $f0, 0xFC(sp)
    sub.s $f2, $f2, $f5
    swc1 $f2, 0xE8(sp)
    madd.s $f2, $f2, $f22
    neg.s $f2, $f2
    mul.s $f2, $f1, $f2
    lwc1 $f1, 0x11C(s4)
    mtc1 zero, $f3
    nop
    c.lt.s $f0, $f3
    sub.s $f1, $f4, $f1
    bc1f L00212854
    swc1 $f1, 0xEC(sp)
    adda.s $f3, $f2
    nop
    div.s $f1, $f0, $f23
    lwc1 $f0, -0x7F20(gp)
    madd.s $f2, $f0, $f1
L00212854:
    mtc1 zero, $f0
    nop
    c.lt.s $f2, $f0
    bc1fl L002128DC
    lw v0, 0xD0(s4)
    lw t9, 0xD0(s1)
    addiu a0, s1, 0xD0
    lw t9, 0x30(t9)
    jalr ra, t9
    addiu a1, sp, 0xB0
    lwc1 $f3, 0x134(s1)
    addiu a0, sp, 0x90
    lwc1 $f2, 0xF4(sp)
    addiu a1, sp, 0xB0
    lwc1 $f1, 0x138(s1)
    addiu a2, sp, 0xA0
    lwc1 $f0, 0xF8(sp)
    lwc1 $f4, 0x130(s1)
    lwc1 $f5, 0xF0(sp)
    sub.s $f2, $f2, $f3
    sw zero, 0xAC(sp)
    sub.s $f1, $f0, $f1
    mula.s $f2, $f22
    msub.s $f0, $f1, $f21
    sub.s $f4, $f5, $f4
    swc1 $f0, 0xA0(sp)
    mula.s $f1, $f20
    msub.s $f0, $f4, $f22
    mula.s $f4, $f21
    swc1 $f0, 0xA4(sp)
    msub.s $f0, $f2, $f20
    jal func_0054F860
    swc1 $f0, 0xA8(sp)
    lw v0, 0xD0(s4)
L002128DC:
    addu v0, v0, s0
    jal func_001F12D0
    lw a0, 0x28(v0)
    jal func_00201C00
    daddu a0, v0, zero
L002128F0:
    addiu s2, s2, 0x1
L002128F4:
    slt v1, s2, s6
    bnel v1, zero, L002125FC
    sll v1, s2, 1
    ld ra, 0x80(sp)
    lwc1 $f23, 0xC(sp)
    lq s6, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s5, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

