/* ASM FALLBACK: 4 C attempts did not reproduce the original (GIF tag constant register allocation) */
#include "common.h"
extern "C" void func_005017D0(void);
extern "C" void func_005017E0(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_00537200(void);
extern "C" void func_005380D0(void);
extern "C" void func_005381F0(void);
extern "C" void func_00539380(void);
extern "C" void func_00539450(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void func_00505730(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a2, zero
    swc1 $f20, 0x0(sp)
    mov.s $f21, $f12
    jal func_005017E0
    mov.s $f20, $f13
    jal func_00537200
    daddu s2, v0, zero
    jal func_005381F0
    daddu a0, s2, zero
    daddu a0, s1, zero
    jal func_00539380
    daddu a1, zero, zero
    daddu a0, s0, zero
    jal func_00539450
    daddu a1, zero, zero
    addiu v1, zero, 0x5
    lui v0, 0x8A
    sd v1, 0x43B0(v0)
    lui a0, 0x8A
    lui v0, 0x77
    lui v1, 0x3
    ld a2, -0x4570(v0)
    ori a1, v1, 0x1003
    lui v1, 0x77
    sd a1, 0x4440(a0)
    ld v1, -0x4540(v1)
    daddu a0, zero, zero
    lui v0, 0x8A
    sd a2, 0x43B8(v0)
    lui v0, 0x8A
    jal func_005380D0
    sd v1, 0x4448(v0)
    lw v0, 0x0(s1)
    srl v0, v0, 1
    bltzl v0, L005057E8
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00505800
    cvt.s.w $f3, $f0
L005057E8:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f3, $f0
    add.s $f3, $f3, $f3
L00505800:
    lw v0, 0x4(s1)
    srl v0, v0, 1
    bltzl v0, L0050581C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00505834
    cvt.s.w $f2, $f0
L0050581C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L00505834:
    lbu a0, 0x3B(s0)
    addiu v1, zero, 0x1
    lw v0, 0x0(s0)
    dsll32 a0, a0, 26
    dsrl32 a0, a0, 28
    sllv v1, v1, a0
    mtc1 v1, $f0
    bltz v0, L00505864
    cvt.s.w $f1, $f0
    mtc1 v0, $f0
    b L00505880
    cvt.s.w $f0, $f0
L00505864:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00505880:
    nop
    nop
    div.s $f1, $f0, $f1
    ld v1, 0x38(s0)
    addiu a0, zero, 0x1
    lw v0, 0x4(s0)
    dsll v1, v1, 30
    dsrl32 v1, v1, 28
    sllv v1, a0, v1
    mtc1 v1, $f0
    bltz v0, L005058BC
    cvt.s.w $f4, $f0
    mtc1 v0, $f0
    b L005058D8
    cvt.s.w $f0, $f0
L005058BC:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L005058D8:
    nop
    nop
    div.s $f0, $f0, $f4
    lui a1, 0x3F00
    lui a0, 0x4500
    lui v1, 0x4180
    lui v0, 0x4F00
    mtc1 a1, $f7
    neg.s $f8, $f3
    sub.s $f7, $f8, $f7
    mtc1 a0, $f6
    nop
    add.s $f6, $f6, $f7
    mtc1 v1, $f5
    nop
    mul.s $f5, $f5, $f6
    mtc1 v0, $f4
    nop
    c.le.s $f4, $f5
    bc1tl L0050593C
    sub.s $f4, $f5, $f4
    cvt.w.s $f4, $f5
    mfc1 a1, $f4
    b L00505954
    lui v1, 0x3F00
L0050593C:
    lui v0, 0x8000
    cvt.w.s $f4, $f4
    mfc1 a1, $f4
    nop
    or a1, a1, v0
    lui v1, 0x3F00
L00505954:
    lui v0, 0x77
    mtc1 v1, $f4
    sw a1, -0x76C0(v0)
    neg.s $f5, $f2
    lui a0, 0x4500
    sub.s $f5, $f5, $f4
    lui v1, 0x4180
    lui v0, 0x4F00
    mtc1 a0, $f4
    nop
    add.s $f5, $f4, $f5
    mtc1 v1, $f4
    nop
    mul.s $f5, $f4, $f5
    mtc1 v0, $f4
    nop
    c.le.s $f4, $f5
    bc1tl L005059B0
    sub.s $f4, $f5, $f4
    cvt.w.s $f4, $f5
    mfc1 a0, $f4
    b L005059C4
    nop
L005059B0:
    lui v0, 0x8000
    cvt.w.s $f4, $f4
    mfc1 a0, $f4
    nop
    or a0, a0, v0
L005059C4:
    lui v0, 0x77
    lui v1, 0x77
    swc1 $f21, -0x76E0(v0)
    sw a0, -0x76BC(v1)
    lui v0, 0x77
    lui v1, 0x4500
    swc1 $f20, -0x76DC(v0)
    lui v0, 0x3F00
    mtc1 v0, $f4
    nop
    sub.s $f3, $f3, $f4
    lui v0, 0x4F00
    mtc1 v1, $f5
    nop
    add.s $f4, $f5, $f3
    lui v1, 0x4180
    mtc1 v1, $f3
    nop
    mul.s $f4, $f3, $f4
    mtc1 v0, $f3
    nop
    c.le.s $f3, $f4
    bc1tl L00505A34
    sub.s $f3, $f4, $f3
    cvt.w.s $f3, $f4
    mfc1 a2, $f3
    b L00505A48
    nop
L00505A34:
    lui v0, 0x8000
    cvt.w.s $f3, $f3
    mfc1 a2, $f3
    nop
    or a2, a2, v0
L00505A48:
    lui v0, 0x77
    lui v1, 0x77
    sw a2, -0x7690(v0)
    swc1 $f20, -0x76AC(v1)
    lui v0, 0x77
    lui v1, 0x4180
    sw a0, -0x768C(v0)
    add.s $f4, $f1, $f21
    lui v0, 0x77
    lui a0, 0x77
    sw a1, -0x7660(v0)
    lui v0, 0x4500
    mtc1 v0, $f3
    lui v0, 0x3F00
    mtc1 v0, $f1
    nop
    sub.s $f1, $f2, $f1
    lui v0, 0x4F00
    add.s $f2, $f3, $f1
    mtc1 v1, $f1
    nop
    mul.s $f2, $f1, $f2
    mtc1 v0, $f1
    nop
    c.le.s $f1, $f2
    bc1t L00505AC4
    swc1 $f4, -0x76B0(a0)
    cvt.w.s $f1, $f2
    mfc1 a1, $f1
    b L00505ADC
    nop
L00505AC4:
    sub.s $f1, $f2, $f1
    lui v0, 0x8000
    cvt.w.s $f1, $f1
    mfc1 a1, $f1
    nop
    or a1, a1, v0
L00505ADC:
    lui v0, 0x77
    lui a0, 0x77
    sw a1, -0x765C(v0)
    swc1 $f21, -0x7680(a0)
    lui v0, 0x77
    lui v1, 0x77
    sw a2, -0x7630(v0)
    add.s $f0, $f0, $f20
    lui v0, 0x77
    addiu a0, zero, 0x1A
    sw a1, -0x762C(v0)
    lui v0, 0x77
    swc1 $f4, -0x7650(v0)
    lui v0, 0x77
    swc1 $f0, -0x764C(v0)
    lui v0, 0x8A
    sd zero, 0x4420(v0)
    swc1 $f0, -0x767C(v1)
    lui v0, 0x8A
    addiu v1, zero, 0x58
    sd a0, 0x4428(v0)
    lui v0, 0x8A
    daddu a0, zero, zero
    sd v1, 0x4430(v0)
    addiu v1, zero, 0x1B
    lui v0, 0x8A
    jal func_005380D0
    sd v1, 0x4438(v0)
    jal func_005371A0
    daddu a0, zero, zero
    lui v1, 0x3002
    ori a0, zero, 0x8004
    ori a1, v1, 0x4000
    addiu s0, v0, 0x10
    dsll32 a1, a1, 0
    addiu v1, zero, 0x412
    or a1, a0, a1
    addiu a2, zero, 0xC0
    sd a1, 0x0(v0)
    daddu a0, s0, zero
    lui a1, 0x77
    sd v1, 0x8(v0)
    jal func_0067EB10
    addiu a1, a1, -0x76E0
    jal func_005371B0
    addiu a0, s0, 0xC0
    jal func_005017D0
    nop
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

