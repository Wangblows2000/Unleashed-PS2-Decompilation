/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00525F00(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_005371F0(void);
extern "C" void func_00537240(void);
extern "C" void func_00537260(void);
#pragma schedule off
extern "C" asm void NeParticle_Model_vfunc05(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    daddu s1, a2, zero
    daddu a0, a3, zero
    jal func_00525F00
    sq s0, 0x0(sp)
    jal func_005371F0
    nop
    jal func_005371A0
    addiu a0, zero, 0x1
    lw a0, 0x14(s3)
    addiu a1, zero, 0x4
    beql a0, a1, L000FF994
    lw s0, 0x18(s3)
    addiu a2, zero, 0x3
    beql a0, a2, L000FF8FC
    lw s0, 0x18(s3)
    addiu a2, zero, 0x2
    beql a0, a2, L000FF7BC
    lw s0, 0x18(s3)
    addiu v1, zero, 0x1
    beql a0, v1, L000FF758
    lw s0, 0x18(s3)
    b L000FFB08
    daddu a0, v0, zero
L000FF758:
    daddu a0, v0, zero
    jal func_00537240
    daddu a3, a1, zero
    daddu a0, zero, zero
L000FF768:
    lwc1 $f0, 0x0(s0)
    addiu a0, a0, 0x1
    slti v1, a0, 0x4
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(v0)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0x10(v0)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x14(v0)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x18(v0)
    addiu s0, s0, 0x18
    bnez v1, L000FF768
    addiu v0, v0, 0x20
    jal func_00537260
    daddu a0, v0, zero
    b L000FFB04
    nop
L000FF7BC:
    daddu a0, v0, zero
    jal func_00537240
    daddu a3, a1, zero
    lui v1, 0x4300
    daddu a1, zero, zero
    mtc1 v1, $f2
    lui a0, 0x8000
    lui v1, 0x4F00
    mtc1 v1, $f1
L000FF7E0:
    lwc1 $f0, 0x0(s0)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(v0)
    lwc1 $f0, 0x0(s2)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1tl L000FF81C
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FF830
    sw v1, 0x10(v0)
L000FF81C:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a0
    sw v1, 0x10(v0)
L000FF830:
    lwc1 $f0, 0x4(s2)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1tl L000FF854
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FF868
    sw v1, 0x14(v0)
L000FF854:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a0
    sw v1, 0x14(v0)
L000FF868:
    lwc1 $f0, 0x8(s2)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1tl L000FF88C
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FF8A0
    sw v1, 0x18(v0)
L000FF88C:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a0
    sw v1, 0x18(v0)
L000FF8A0:
    lwc1 $f0, 0xC(s2)
    mul.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1tl L000FF8C4
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FF8D8
    sw v1, 0x1C(v0)
L000FF8C4:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a0
    sw v1, 0x1C(v0)
L000FF8D8:
    addiu a1, a1, 0x1
    slti v1, a1, 0x4
    addiu s0, s0, 0x10
    bnez v1, L000FF7E0
    addiu v0, v0, 0x20
    jal func_00537260
    daddu a0, v0, zero
    b L000FFB04
    nop
L000FF8FC:
    daddu a0, v0, zero
    jal func_00537240
    daddu a3, a1, zero
    daddu a2, zero, zero
L000FF90C:
    lwc1 $f0, 0x0(s0)
    sll a1, a2, 2
    addiu a2, a2, 0x1
    slti v1, a2, 0x4
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(v0)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0x10(v0)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x14(v0)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x18(v0)
    addiu s0, s0, 0x20
    lw a0, 0x1C(s3)
    lwc1 $f0, 0x0(s1)
    addu a0, a0, a1
    lwc1 $f1, 0x0(a0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x20(v0)
    lw a0, 0x1C(s3)
    lwc1 $f0, 0x4(s1)
    addu a0, a0, a1
    lwc1 $f1, 0x10(a0)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x24(v0)
    bnez v1, L000FF90C
    addiu v0, v0, 0x30
    jal func_00537260
    daddu a0, v0, zero
    b L000FFB04
    nop
L000FF994:
    daddu a0, v0, zero
    addiu a2, zero, 0x3
    jal func_00537240
    daddu a3, a1, zero
    lui v1, 0x4300
    daddu a3, zero, zero
    mtc1 v1, $f3
    lui a2, 0x8000
    lui v1, 0x4F00
    mtc1 v1, $f2
L000FF9BC:
    lwc1 $f0, 0x0(s0)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(v0)
    lwc1 $f0, 0x0(s2)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L000FF9F8
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FFA0C
    sw v1, 0x10(v0)
L000FF9F8:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a2
    sw v1, 0x10(v0)
L000FFA0C:
    lwc1 $f0, 0x4(s2)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L000FFA30
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FFA44
    sw v1, 0x14(v0)
L000FFA30:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a2
    sw v1, 0x14(v0)
L000FFA44:
    lwc1 $f0, 0x8(s2)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L000FFA68
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FFA7C
    sw v1, 0x18(v0)
L000FFA68:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a2
    sw v1, 0x18(v0)
L000FFA7C:
    lwc1 $f0, 0xC(s2)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L000FFAA0
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    b L000FFAB4
    sw v1, 0x1C(v0)
L000FFAA0:
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a2
    sw v1, 0x1C(v0)
L000FFAB4:
    sll a1, a3, 2
    lw a0, 0x1C(s3)
    addiu a3, a3, 0x1
    lwc1 $f0, 0x0(s1)
    slti v1, a3, 0x4
    addiu s0, s0, 0x18
    addu a0, a0, a1
    lwc1 $f1, 0x0(a0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x20(v0)
    lw a0, 0x1C(s3)
    lwc1 $f0, 0x4(s1)
    addu a0, a0, a1
    lwc1 $f1, 0x10(a0)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x24(v0)
    bnez v1, L000FF9BC
    addiu v0, v0, 0x30
    jal func_00537260
    daddu a0, v0, zero
L000FFB04:
    daddu a0, v0, zero
L000FFB08:
    jal func_005371B0
    nop
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* NeParticle_Model_vfunc05 was func_000FF6E0 (address 0x000FF6E0); evidence: analysis/naming/names.csv */
