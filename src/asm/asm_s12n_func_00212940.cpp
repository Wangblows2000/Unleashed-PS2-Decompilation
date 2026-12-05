/* ASM FALLBACK: 5 C attempts did not reproduce the original (frame size, kind test and contact copy order) */
#include "common.h"
extern "C" void func_0020FF60(void);
extern "C" void func_00210000(void);
extern "C" void func_0054A410(void);
extern "C" void func_0054A4D0(void);
extern "C" void func_0054F860(void);
extern "C" void func_005CF460(void);
extern "C" void func_005F38B0(void);
extern "C" void func_005F38C0(void);
extern "C" void func_005F4410(void);
#pragma schedule off
extern "C" asm void func_00212940(void) {
    addiu sp, sp, -0x120
    addiu v1, zero, 0x1
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f21, $f12
    swc1 $f21, 0xF4(sp)
    lb a0, 0x18(a2)
    bne a0, v1, L00212984
    daddu s1, a1, zero
    lb v1, 0x10(a2)
    b L00212988
    addu s0, a2, v1
L00212984:
    daddu s0, zero, zero
L00212988:
    beql s0, zero, L00212DAC
    ld ra, 0x40(sp)
    lbu a0, 0xD8(s0)
    xori v1, a0, 0x7
    sltiu v1, v1, 0x1
    bnez v1, L002129B8
    daddiu a1, zero, 0x1
    xori v1, a0, 0x6
    sltiu v1, v1, 0x1
    bnel v1, zero, L002129BC
    dsll32 v1, a1, 24
    daddu a1, zero, zero
L002129B8:
    dsll32 v1, a1, 24
L002129BC:
    dsra32 v1, v1, 24
    bnez v1, L00212DA8
    nop
    lwc1 $f0, 0x0(a3)
    daddu a0, s0, zero
    swc1 $f0, 0xD0(sp)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0xD4(sp)
    lwc1 $f0, 0x8(a3)
    swc1 $f0, 0xD8(sp)
    lwc1 $f0, 0xC(a3)
    swc1 $f0, 0xDC(sp)
    lwc1 $f1, 0x1C(a3)
    swc1 $f1, 0xDC(sp)
    lwc1 $f0, 0x10(a3)
    swc1 $f0, 0xE0(sp)
    lwc1 $f0, 0x14(a3)
    swc1 $f0, 0xE4(sp)
    lwc1 $f0, 0x18(a3)
    swc1 $f0, 0xE8(sp)
    sw s0, 0x100(sp)
    jal func_00210000
    swc1 $f1, 0xEC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD0
    jal func_0020FF60
    addiu a2, sp, 0xC0
    lwc1 $f2, 0x110(s2)
    lwc1 $f0, 0xC0(sp)
    lwc1 $f8, 0xC4(sp)
    lwc1 $f7, 0xC8(sp)
    sub.s $f10, $f0, $f2
    swc1 $f10, 0xC0(sp)
    lwc1 $f9, 0x114(s2)
    lwc1 $f2, 0xE4(sp)
    lwc1 $f3, 0xE0(sp)
    sub.s $f8, $f8, $f9
    mula.s $f8, $f2
    swc1 $f8, 0xC4(sp)
    lwc1 $f2, 0x118(s2)
    lwc1 $f5, 0xE8(sp)
    lwc1 $f1, -0x7E50(gp)
    sub.s $f2, $f7, $f2
    madda.s $f10, $f3
    madd.s $f3, $f2, $f5
    swc1 $f2, 0xC8(sp)
    neg.s $f2, $f3
    lwc1 $f5, 0x11C(s2)
    mul.s $f20, $f1, $f2
    lwc1 $f6, 0xCC(sp)
    lwc1 $f0, 0xDC(sp)
    mtc1 zero, $f4
    nop
    sub.s $f1, $f6, $f5
    c.lt.s $f0, $f4
    swc1 $f3, 0xF8(sp)
    bc1f L00212AB8
    swc1 $f1, 0xCC(sp)
    adda.s $f4, $f20
    nop
    div.s $f1, $f0, $f21
    lwc1 $f0, -0x7F20(gp)
    madd.s $f20, $f0, $f1
L00212AB8:
    lwc1 $f1, 0xD8(sp)
    sw zero, 0xAC(sp)
    mtc1 zero, $f0
    sw zero, 0xA8(sp)
    lwc1 $f3, 0xD0(sp)
    sw zero, 0xA4(sp)
    swc1 $f1, 0xB8(sp)
    sw zero, 0xA0(sp)
    lwc1 $f2, 0xD4(sp)
    lwc1 $f1, 0xDC(sp)
    c.lt.s $f20, $f0
    swc1 $f3, 0xB0(sp)
    swc1 $f2, 0xB4(sp)
    bc1f L00212C00
    swc1 $f1, 0xBC(sp)
    lw t9, 0xD0(s0)
    addiu a0, s0, 0xD0
    lw t9, 0x30(t9)
    jalr ra, t9
    addiu a1, sp, 0x70
    lwc1 $f2, 0xD0(sp)
    addiu a0, sp, 0x50
    lwc1 $f1, 0x130(s0)
    addiu a1, sp, 0x70
    lwc1 $f6, 0x134(s0)
    addiu a2, sp, 0x60
    lwc1 $f5, 0xD4(sp)
    sub.s $f7, $f2, $f1
    lwc1 $f4, 0x138(s0)
    lwc1 $f0, 0xD8(sp)
    sub.s $f5, $f5, $f6
    sw zero, 0x6C(sp)
    lwc1 $f2, 0xE8(sp)
    sub.s $f4, $f0, $f4
    lwc1 $f3, 0xE4(sp)
    mula.s $f5, $f2
    lwc1 $f1, 0xE0(sp)
    msub.s $f0, $f4, $f3
    swc1 $f0, 0x60(sp)
    mula.s $f4, $f1
    msub.s $f0, $f7, $f2
    mula.s $f7, $f3
    swc1 $f0, 0x64(sp)
    msub.s $f0, $f5, $f1
    jal func_0054F860
    swc1 $f0, 0x68(sp)
    lwc1 $f1, 0x54(sp)
    lwc1 $f0, 0x64(sp)
    lwc1 $f3, 0x50(sp)
    lwc1 $f2, 0x60(sp)
    mula.s $f1, $f0
    lwc1 $f5, 0x58(sp)
    lwc1 $f4, 0x68(sp)
    madda.s $f3, $f2
    madd.s $f1, $f5, $f4
    swc1 $f1, 0xFC(sp)
    lwc1 $f0, 0x19C(s0)
    add.s $f0, $f1, $f0
    div.s $f1, $f20, $f0
    swc1 $f0, 0xFC(sp)
    swc1 $f1, 0xF0(sp)
    lwc1 $f0, 0x88(s2)
    neg.s $f0, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f1, $f0
    bc1fl L00212BCC
    lwc1 $f4, 0xF0(sp)
    swc1 $f0, 0xF0(sp)
    lwc1 $f4, 0xF0(sp)
L00212BCC:
    lwc1 $f0, 0xE0(sp)
    lwc1 $f2, 0xE4(sp)
    lwc1 $f1, 0xE8(sp)
    mul.s $f3, $f4, $f0
    lwc1 $f0, 0xEC(sp)
    mul.s $f2, $f4, $f2
    mul.s $f1, $f4, $f1
    mul.s $f0, $f4, $f0
    swc1 $f3, 0xA0(sp)
    swc1 $f2, 0xA4(sp)
    swc1 $f1, 0xA8(sp)
    b L00212C0C
    swc1 $f0, 0xAC(sp)
L00212C00:
    swc1 $f0, 0xF0(sp)
    lwc1 $f0, 0x19C(s0)
    swc1 $f0, 0xFC(sp)
L00212C0C:
    lwc1 $f0, 0x8(s1)
    lwc1 $f1, 0x4(s1)
    lwc1 $f2, 0x0(s1)
    mul.s $f3, $f21, $f0
    mul.s $f1, $f21, $f1
    lwc1 $f8, 0xE4(sp)
    mul.s $f2, $f21, $f2
    mula.s $f1, $f8
    lwc1 $f9, 0xE0(sp)
    lwc1 $f0, 0xF8(sp)
    mtc1 zero, $f1
    lwc1 $f7, 0xE8(sp)
    madda.s $f2, $f9
    c.lt.s $f0, $f1
    bc1f L00212C50
    madd.s $f6, $f3, $f7
    sub.s $f6, $f6, $f0
L00212C50:
    lui v0, 0xB400
    mtc1 v0, $f0
    nop
    c.lt.s $f6, $f0
    bc1fl L00212CBC
    lw v0, 0xB4(s2)
    lwc1 $f0, 0x8C(s2)
    lwc1 $f5, 0xA0(sp)
    mtc1 zero, $f4
    mul.s $f6, $f6, $f0
    adda.s $f4, $f5
    madd.s $f5, $f6, $f9
    lwc1 $f3, 0xA4(sp)
    lwc1 $f2, 0xA8(sp)
    lwc1 $f0, 0xAC(sp)
    adda.s $f4, $f3
    madd.s $f3, $f6, $f8
    adda.s $f4, $f2
    madd.s $f2, $f6, $f7
    lwc1 $f1, 0xEC(sp)
    adda.s $f4, $f0
    swc1 $f5, 0xA0(sp)
    madd.s $f0, $f6, $f1
    swc1 $f3, 0xA4(sp)
    swc1 $f2, 0xA8(sp)
    swc1 $f0, 0xAC(sp)
    lw v0, 0xB4(s2)
L00212CBC:
    b L00212CF4
    addiu s1, v0, -0x1
L00212CC4:
    sll v1, s1, 3
    addu v0, v0, v1
    lw a0, 0x0(v0)
    beql a0, zero, L00212CF4
    addiu s1, s1, -0x1
    lw t9, 0x0(a0)
    daddu a1, s2, zero
    addiu a2, sp, 0xD0
    lw t9, 0x1C(t9)
    jalr ra, t9
    addiu a3, sp, 0xA0
    addiu s1, s1, -0x1
L00212CF4:
    bgezl s1, L00212CC4
    lw v0, 0xB8(s2)
    lw a0, 0x8(s0)
    beqz a0, L00212D10
    sw a0, 0x11C(sp)
    jal func_005F38B0
    nop
L00212D10:
    lw s1, 0x8(s0)
    beqz s1, L00212D30
    sw s1, 0x118(sp)
    jal func_0054A410
    addiu a0, s1, 0x98
    lw v0, 0x54(s1)
    jal func_0054A410
    addiu a0, v0, 0x8
L00212D30:
    beqz s0, L00212D40
    sw s0, 0x114(sp)
    jal func_005F4410
    daddu a0, s0, zero
L00212D40:
    jal func_005CF460
    daddu a0, s0, zero
    lw t9, 0xD0(s0)
    addiu a0, s0, 0xD0
    addiu a1, sp, 0xA0
    lw t9, 0x54(t9)
    jalr ra, t9
    addiu a2, sp, 0xB0
    lw v1, 0x114(sp)
    beql v1, zero, L00212D78
    lw s0, 0x118(sp)
    jal func_0054A4D0
    addiu a0, v1, 0x68
    lw s0, 0x118(sp)
L00212D78:
    beql s0, zero, L00212D98
    lw a0, 0x11C(sp)
    lw v0, 0x54(s0)
    jal func_0054A4D0
    addiu a0, v0, 0x8
    jal func_0054A4D0
    addiu a0, s0, 0x98
    lw a0, 0x11C(sp)
L00212D98:
    beqz a0, L00212DA8
    nop
    jal func_005F38C0
    nop
L00212DA8:
    ld ra, 0x40(sp)
L00212DAC:
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

