/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010D330(void);
extern "C" void func_0010D340(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00445760(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003B4190(void) {
    addiu sp, sp, -0x90
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lui a0, 0x88
    mov.s $f20, $f12
    jal func_0010D330
    addiu a0, a0, -0x850
    bnel v0, zero, L003B4618
    ld ra, 0x40(sp)
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    bnez v0, L003B4614
    nop
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    beqz v1, L003B422C
    lw s0, 0xA58(s1)
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    jal func_00217440
    addiu a2, a2, -0x130
    bnez v0, L003B4614
    nop
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s0, zero
    addiu a1, a1, 0x6E0
    jal func_00218A70
    addiu a2, a2, 0xA38
    b L003B4614
    nop
L003B422C:
    lwc1 $f1, 0xC08(s1)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L003B42FC
    lwc1 $f0, -0x62C0(gp)
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    jal func_00217440
    addiu a2, a2, 0x10E0
    bnez v0, L003B4614
    nop
    lw a1, 0x86C(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x88
    addiu a2, a2, 0x6E0
    addiu a3, a3, 0x10E0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA38
    jal func_00218A70
    daddu a3, s0, zero
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA28
    jal func_00218A70
    daddu a3, s0, zero
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s0, zero
    addiu a1, a1, 0x6E0
    jal func_00218A70
    addiu a2, a2, 0xA18
    b L003B4614
    nop
    lwc1 $f0, -0x62C0(gp)
L003B42FC:
    add.s $f0, $f20, $f0
    c.le.s $f0, $f1
    bc1tl L003B4388
    lwc1 $f0, 0xC08(s1)
    c.le.s $f1, $f20
    bc1t L003B4384
    nop
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x6E0
    beqz v0, L003B4384
    nop
    lw a1, 0x86C(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x80
    addiu a2, a2, 0x6E0
    addiu a3, a3, 0x10F0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA38
    jal func_00218A70
    daddu a3, s0, zero
L003B4384:
    lwc1 $f0, 0xC08(s1)
L003B4388:
    c.le.s $f20, $f0
    bc1tl L003B44A0
    lwc1 $f2, 0xC08(s1)
    lw v0, -0x62BC(gp)
    sltu at, s0, v0
    beql at, zero, L003B4484
    lui v1, 0xBF80
    lw a1, 0x86C(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x78
    addiu a2, a2, 0x6E0
    addiu a3, a3, 0x1100
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lw a0, 0x86C(s1)
    addiu s2, s0, 0x1
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA18
    jal func_00218A70
    daddu a3, s2, zero
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s2, zero
    addiu a1, a1, 0x6E0
    jal func_00218A70
    addiu a2, a2, 0xA28
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA38
    jal func_00218A70
    daddu a3, s0, zero
    daddu v0, s2, zero
    daddu v1, zero, zero
    b L003B446C
    sw v0, 0xA58(s1)
    sll v0, v1, 2
L003B4448:
    addu v0, s1, v0
    lwc1 $f1, 0xC0C(v0)
    lwc1 $f0, 0xC08(s1)
    c.lt.s $f0, $f1
    bc1fl L003B446C
    addiu v1, v1, 0x1
    b L003B4490
    swc1 $f1, 0xC08(s1)
    addiu v1, v1, 0x1
L003B446C:
    sltiu v0, v1, 0x3
    bnel v0, zero, L003B4448
    sll v0, v1, 2
    b L003B4494
    daddu a0, s1, zero
    lui v1, 0xBF80
L003B4484:
    addiu v0, s0, 0x1
    sw v1, 0xC08(s1)
    sw v0, 0xA58(s1)
L003B4490:
    daddu a0, s1, zero
L003B4494:
    jal func_00445760
    nop
    lwc1 $f2, 0xC08(s1)
L003B44A0:
    mtc1 zero, $f0
    nop
    c.le.s $f2, $f0
    bc1t L003B4614
    nop
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    bc1tl L003B44E0
    sub.s $f0, $f2, $f0
    cvt.w.s $f0, $f2
    mfc1 a1, $f0
    b L003B44F8
    lui v1, 0x4270
    sub.s $f0, $f2, $f0
L003B44E0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
    lui v1, 0x4270
L003B44F8:
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    div.s $f1, $f2, $f0
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003B4534
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L003B454C
    addiu v0, zero, 0x3C
    sub.s $f0, $f1, $f0
L003B4534:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L003B454C:
    divu v1, v0
    mfhi a2
    bltzl a1, L003B456C
    srl v1, a1, 1
    mtc1 a1, $f0
    b L003B4584
    cvt.s.w $f0, $f0
    srl v1, a1, 1
L003B456C:
    andi v0, a1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003B4584:
    sub.s $f1, $f2, $f0
    lui v1, 0x447A
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003B45C4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L003B45DC
    addiu v0, zero, 0x3C
    sub.s $f0, $f1, $f0
L003B45C4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, v0
    addiu v0, zero, 0x3C
L003B45DC:
    addiu a0, sp, 0x50
    divu a1, v0
    lui a1, 0x7F
    nop
    mfhi a3
    jal func_00681230
    addiu a1, a1, 0x700
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0x10D0
    jal func_00218D20
    addiu a3, sp, 0x50
L003B4614:
    ld ra, 0x40(sp)
L003B4618:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

