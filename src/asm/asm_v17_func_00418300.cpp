/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DA3B0(void);
extern "C" void func_000DAB50(void);
extern "C" void func_00418AE0(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
#pragma schedule off
extern "C" asm void func_00418300(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    beqz v1, L00418330
    daddu s0, a0, zero
    b L00418628
    sb zero, -0x4940(gp)
L00418330:
    lbu v1, -0x4940(gp)
    beql v1, zero, L0041862C
    ld ra, 0x40(sp)
    lbu v0, -0x491C(gp)
    beqz v0, L00418350
    nop
    jal func_00418AE0
    nop
L00418350:
    lui a0, 0x89
    jal func_000DAB50
    addiu a0, a0, 0x2190
    jal func_00525660
    daddu a0, zero, zero
    daddu a0, zero, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00525710
    daddu a3, zero, zero
    addiu s0, s0, 0x20
    daddu s3, zero, zero
L00418380:
    lbu v1, 0x124(s0)
    beql v1, zero, L0041861C
    addiu s3, s3, 0x1
    lbu v1, 0x125(s0)
    beqz v1, L00418618
    nop
    daddu s1, zero, zero
    lbu v1, 0x124(s0)
L004183A0:
    beql v1, zero, L0041860C
    addiu s1, s1, 0x1
    lbu v1, 0x125(s0)
    beqz v1, L00418608
    nop
    lui a0, 0x89
    jal func_000DA3B0
    addiu a0, a0, 0x2190
    daddu a0, v0, zero
    jal func_005256E0
    daddu a1, s1, zero
    addiu a0, zero, 0x2
    jal func_00525760
    addiu a1, zero, 0x1
    b L004185F4
    daddu s2, zero, zero
L004183E0:
    beql s2, zero, L004183F4
    lbu v1, 0x125(s0)
    beqz s1, L00418600
    nop
    lbu v1, 0x125(s0)
L004183F4:
    sll a1, s2, 2
    addu a0, s0, a1
    addiu v0, zero, 0x2
    bne v1, v0, L004184B8
    addiu a0, a0, 0xD0
    lwc1 $f2, 0x0(a0)
    lui v0, 0x3E80
    mtc1 zero, $f0
    mtc1 v0, $f1
    nop
    adda.s $f0, $f2
    neg.s $f2, $f2
    madd.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00418438
    swc1 $f1, 0x0(a0)
    swc1 $f0, 0x0(a0)
L00418438:
    lwc1 $f1, 0xD0(s0)
    lwc1 $f0, -0x7EE4(gp)
    c.lt.s $f1, $f0
    bc1fl L00418458
    lwc1 $f1, 0x0(a0)
    sb zero, 0x125(s0)
    b L00418600
    sb zero, 0x124(s0)
L00418458:
    lui v0, 0x437F
    mtc1 v0, $f2
    lui v0, 0x4F00
    mul.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0041848C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L004184A4
    addiu v0, zero, -0x100
L0041848C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    addiu v0, zero, -0x100
L004184A4:
    sw v0, 0xC4(s0)
    sw v0, 0xB0(s0)
    sw v0, 0x9C(s0)
    b L00418510
    sw v0, 0x88(s0)
L004184B8:
    lui v0, 0x89
    lui v1, 0x437F
    addiu v0, v0, 0x21B0
    addu a0, v0, a1
    lwc1 $f1, 0x0(a0)
    lui v0, 0x4F00
    mtc1 v1, $f2
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L004184FC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L00418510
    nop
L004184FC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L00418510:
    addiu v1, zero, -0x100
    lui v0, 0x425C
    sw v1, 0xC4(s0)
    mtc1 v0, $f3
    sw v1, 0xB0(s0)
    sw v1, 0x9C(s0)
    sw v1, 0x88(s0)
    lw v0, 0xC4(s0)
    or v1, v0, a0
    sw v1, 0xC4(s0)
    lw v0, 0xB0(s0)
    or v1, v0, v1
    sw v1, 0xB0(s0)
    lw v0, 0x9C(s0)
    or v1, v0, v1
    sw v1, 0x9C(s0)
    lw v0, 0x88(s0)
    or v0, v0, v1
    bnez s2, L00418574
    sw v0, 0x88(s0)
    beqz s1, L00418574
    nop
    lwc1 $f0, -0x7EFC(gp)
    b L0041858C
    mul.s $f3, $f3, $f0
L00418574:
    beql s1, zero, L00418590
    lui v1, 0x3F00
    lui v0, 0x3E80
    mtc1 v0, $f0
    nop
    mul.s $f3, $f3, $f0
L0041858C:
    lui v1, 0x3F00
L00418590:
    sll v0, s2, 3
    mtc1 v1, $f0
    addu a3, s0, v0
    mul.s $f1, $f0, $f3
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    addiu a1, s0, 0x80
    addiu a2, zero, 0x4
    lwc1 $f0, 0x0(a3)
    lwc1 $f2, 0x4(a3)
    mtc1 v0, $f12
    sub.s $f0, $f0, $f1
    sub.s $f2, $f2, $f1
    swc1 $f0, 0x80(s0)
    swc1 $f2, 0x84(s0)
    swc1 $f0, 0x94(s0)
    add.s $f1, $f3, $f2
    add.s $f0, $f3, $f0
    swc1 $f1, 0x98(s0)
    swc1 $f0, 0xA8(s0)
    swc1 $f2, 0xAC(s0)
    swc1 $f0, 0xBC(s0)
    jal func_00525A30
    swc1 $f1, 0xC0(s0)
    addiu s2, s2, 0x1
L004185F4:
    slti v0, s2, 0x10
    bnez v0, L004183E0
    nop
L00418600:
    jal func_00525EC0
    nop
L00418608:
    addiu s1, s1, 0x1
L0041860C:
    slti v1, s1, 0x2
    bnel v1, zero, L004183A0
    lbu v1, 0x124(s0)
L00418618:
    addiu s3, s3, 0x1
L0041861C:
    slti v1, s3, 0x8
    bnez v1, L00418380
    addiu s0, s0, 0x128
L00418628:
    ld ra, 0x40(sp)
L0041862C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

