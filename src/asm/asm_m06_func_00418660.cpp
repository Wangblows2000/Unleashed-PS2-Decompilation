/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_00418660(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lwc1 $f0, 0x0(a2)
    lw v1, -0x4950(gp)
    daddu s0, zero, zero
    swc1 $f0, -0x4948(gp)
    addiu s1, v1, 0x20
    lwc1 $f0, 0x4(a2)
    swc1 $f0, -0x4944(gp)
    b L00418808
    sb zero, -0x493C(gp)
    lbu v1, 0x124(s1)
L004186A8:
    bnel v1, zero, L00418804
    addiu s0, s0, 0x1
    beql s3, zero, L00418818
    ld ra, 0x40(sp)
    addiu v0, zero, 0x1
    addiu s3, s3, -0x1
    sb v0, 0x124(s1)
    lwc1 $f0, 0x0(s2)
    lui a1, 0x89
    daddu a3, zero, zero
    addiu a1, a1, 0x21B0
    swc1 $f0, 0x110(s1)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x114(s1)
L004186E0:
    lwc1 $f0, 0x110(s1)
    sll v1, a3, 3
    sll v0, a3, 2
    addu a2, s1, v1
    addu a0, a1, v0
    addu v1, s1, v0
    swc1 $f0, 0x0(a2)
    addiu a3, a3, 0x1
    lwc1 $f0, 0x114(s1)
    slti v0, a3, 0x10
    swc1 $f0, 0x4(a2)
    lwc1 $f0, 0x0(a0)
    bnez v0, L004186E0
    swc1 $f0, 0xD0(v1)
    lwc1 $f0, 0x0(s2)
    lui v0, 0x425C
    mtc1 v0, $f1
    nop
    swc1 $f0, 0x80(s1)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x84(s1)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0x94(s1)
    lwc1 $f0, 0x4(s2)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x98(s1)
    lwc1 $f0, 0x0(s2)
    add.s $f0, $f1, $f0
    swc1 $f0, 0xA8(s1)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0xAC(s1)
    lwc1 $f0, 0x0(s2)
    add.s $f0, $f1, $f0
    swc1 $f0, 0xBC(s1)
    lwc1 $f0, 0x4(s2)
    add.s $f0, $f1, $f0
    jal func_00680488
    swc1 $f0, 0xC0(s1)
    mtc1 v0, $f0
    lui a0, 0x3000
    cvt.s.w $f1, $f0
    lui v1, 0x41A0
    lui v0, 0x4170
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    sub.s $f0, $f1, $f0
    jal func_00680488
    swc1 $f0, 0x118(s1)
    mtc1 v0, $f0
    lui a2, 0x3000
    cvt.s.w $f1, $f0
    lui a1, 0x40A0
    lui a0, 0x4220
    addiu v1, zero, 0x1
    mtc1 a2, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 a1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 a0, $f0
    nop
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x11C(s1)
    sw zero, 0x120(s1)
    sb v1, 0x125(s1)
    addiu s0, s0, 0x1
L00418804:
    addiu s1, s1, 0x128
L00418808:
    slti v1, s0, 0x8
    bnel v1, zero, L004186A8
    lbu v1, 0x124(s1)
    ld ra, 0x40(sp)
L00418818:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

