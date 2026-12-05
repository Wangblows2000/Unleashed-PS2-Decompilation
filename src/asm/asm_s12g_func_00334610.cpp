/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000F98C0(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_00218D20(void);
extern "C" void func_00218F40(void);
extern "C" void func_00333940(void);
extern "C" void func_0067B530(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_00334610(void) {
    addiu sp, sp, -0xB0
    addiu v0, zero, 0x18
    sd ra, 0x20(sp)
    addiu v1, sp, 0x30
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f21, 0x134(a0)
    lwc1 $f20, 0x130(a0)
    beqz v1, L00334658
    daddu s0, a0, zero
L0033463C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0033463C
    nop
L00334658:
    lui v0, 0x4270
    mtc1 v0, $f12
    mtc1 zero, $f13
    jal func_0067B530
    nop
    lwc1 $f1, -0x777C(gp)
    lui v0, 0x4270
    mtc1 v0, $f12
    mtc1 zero, $f13
    mul.s $f0, $f1, $f0
    jal func_0067B530
    swc1 $f0, 0x30(sp)
    lui v0, 0x4270
    mtc1 v0, $f12
    mtc1 zero, $f13
    jal func_0067B530
    swc1 $f0, 0x34(sp)
    lui v1, 0x4120
    lui v0, 0x4270
    mtc1 v1, $f1
    nop
    mul.s $f0, $f1, $f0
    mtc1 v0, $f12
    mtc1 zero, $f13
    jal func_0067B530
    swc1 $f0, 0x38(sp)
    lui v1, 0x4270
    lui v0, 0x3F80
    mtc1 v1, $f12
    nop
    mul.s $f0, $f12, $f0
    mtc1 v0, $f13
    jal func_0067B530
    swc1 $f0, 0x3C(sp)
    lui v0, 0x4120
    lui v1, 0x4270
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    lui v0, 0x3F80
    mtc1 v1, $f12
    mtc1 v0, $f13
    jal func_0067B530
    swc1 $f0, 0x40(sp)
    lui v1, 0x4270
    lb v0, -0x4C08(gp)
    mtc1 v1, $f1
    nop
    mul.s $f0, $f1, $f0
    bnez v0, L00334740
    swc1 $f0, 0x44(sp)
    lwc1 $f0, -0x75C0(gp)
    lui v1, 0x4000
    mtc1 v1, $f1
    addiu v0, zero, 0x1
    sb v0, -0x4C08(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, -0x4C0C(gp)
L00334740:
    b L00334770
    daddu v1, zero, zero
L00334748:
    addu v0, v0, sp
    lwc1 $f1, 0x30(v0)
    c.lt.s $f21, $f1
    bc1fl L00334770
    addiu v1, v1, 0x1
    lwc1 $f0, -0x4C0C(gp)
    jal func_001EC4E0
    mul.s $f12, $f0, $f1
    b L0033477C
    add.s $f21, $f21, $f0
L00334770:
    sltiu v0, v1, 0x6
    bnel v0, zero, L00334748
    sll v0, v1, 2
L0033477C:
    c.lt.s $f21, $f20
    bc1tl L00334790
    swc1 $f21, 0x134(s0)
    mov.s $f21, $f20
    swc1 $f21, 0x134(s0)
L00334790:
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s0, 0x1A4
    lwc1 $f20, 0x130(s0)
    addiu a1, a1, 0x50D0
    jal func_00218F40
    addiu a2, a2, 0x5168
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0xA0
    addiu a0, sp, 0x90
    jal func_000F98C0
    addiu a1, sp, 0xA0
    mov.s $f12, $f21
    daddu a0, s0, zero
    mov.s $f13, $f20
    addiu a1, sp, 0x70
    jal func_00333940
    addiu a2, sp, 0x90
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s0, 0x1A4
    addiu a1, a1, 0x50D0
    addiu a2, a2, 0x5168
    jal func_00218D20
    addiu a3, sp, 0x70
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lwc1 $f3, 0x134(s0)
    lwc1 $f0, 0x130(s0)
    c.lt.s $f3, $f0
    bc1tl L003349E8
    lwc1 $f1, 0x134(s0)
    lwc1 $f1, -0x6518(gp)
    lwc1 $f0, -0x651C(gp)
    mul.s $f2, $f1, $f0
    c.le.s $f2, $f3
    bc1fl L00334844
    lui v0, 0x4F00
    b L003348F8
    addiu t0, zero, 0x3E7
L00334844:
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f3
    bc1tl L00334868
    sub.s $f0, $f3, $f0
    cvt.w.s $f0, $f3
    mfc1 a0, $f0
    b L0033487C
    nop
L00334868:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L0033487C:
    bltzl a0, L00334890
    srl v1, a0, 1
    mtc1 a0, $f0
    b L003348A8
    cvt.s.w $f0, $f0
L00334890:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003348A8:
    sub.s $f1, $f3, $f0
    lui v1, 0x447A
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003348E4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L003348F8
    nop
L003348E4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, v0
L003348F8:
    c.le.s $f2, $f3
    bc1fl L0033490C
    lui v0, 0x4F00
    b L00334950
    addiu a3, zero, 0x3B
L0033490C:
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f3
    bc1tl L00334930
    sub.s $f0, $f3, $f0
    cvt.w.s $f0, $f3
    mfc1 v1, $f0
    b L00334948
    addiu v0, zero, 0x3C
L00334930:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L00334948:
    divu v1, v0
    mfhi a3
L00334950:
    c.le.s $f2, $f3
    bc1fl L00334964
    lui v1, 0x4270
    b L003349BC
    addiu a2, zero, 0x3B
L00334964:
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    div.s $f1, $f3, $f0
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0033499C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L003349B4
    addiu v0, zero, 0x3C
L0033499C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L003349B4:
    divu v1, v0
    mfhi a2
L003349BC:
    lw a1, -0x6520(gp)
    jal func_00681230
    addiu a0, sp, 0x50
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s0, 0x1A4
    addiu a1, a1, 0x50D0
    addiu a2, a2, 0x5168
    jal func_00218D20
    addiu a3, sp, 0x50
    lwc1 $f1, 0x134(s0)
L003349E8:
    lwc1 $f0, 0x130(s0)
    c.lt.s $f1, $f0
    bc1tl L00334A10
    ld ra, 0x20(sp)
    lw v1, 0x124(s0)
    bltz v1, L00334A0C
    addiu a0, s0, 0x124
    addiu v1, v1, 0x1
    sw v1, 0x0(a0)
L00334A0C:
    ld ra, 0x20(sp)
L00334A10:
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

