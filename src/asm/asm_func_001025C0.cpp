/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000FED00(void);
extern "C" void func_000FED50(void);
extern "C" void func_000FEDA0(void);
extern "C" void func_000FEDE0(void);
extern "C" void func_000FEED0(void);
extern "C" void func_000FEF30(void);
extern "C" void func_000FEF70(void);
extern "C" void func_000FEFB0(void);
extern "C" void func_000FF040(void);
extern "C" void func_000FF050(void);
extern "C" void func_000FF060(void);
extern "C" void func_00516E00(void);
extern "C" void func_00517F30(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_001025C0(void) {
    addiu sp, sp, -0x100
    sd ra, 0x80(sp)
    lwc1 $f0, -0x7EF8(gp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    daddu s4, a1, zero
    sq s2, 0x40(sp)
    daddu s3, a2, zero
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f23, 0x17C(a1)
    c.le.s $f23, $f0
    bc1t L00102618
    daddu s2, a3, zero
    b L00102620
    lwc1 $f22, 0x180(s4)
L00102618:
    mov.s $f23, $f0
    lwc1 $f22, 0x180(s4)
L00102620:
    lwc1 $f0, -0x7EF8(gp)
    c.le.s $f22, $f0
    bc1tl L00102630
    mov.s $f22, $f0
L00102630:
    jal func_00680488
    nop
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    bltzl a0, L00102658
    srl v1, a0, 1
    mtc1 a0, $f0
    b L00102670
    cvt.s.w $f0, $f0
L00102658:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102670:
    jal func_000FF040
    mul.s $f21, $f1, $f0
    lw v1, 0x174(s4)
    addiu v0, zero, 0x1
    bnel v1, v0, L00102750
    lwc1 $f1, 0x8(s2)
    lwc1 $f1, 0x8(s3)
    lwc1 $f0, 0x0(s3)
    mula.s $f1, $f1
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lwc1 $f12, 0x0(s3)
    lwc1 $f13, 0x8(s3)
    lwc1 $f20, -0x7EBC(gp)
    jal func_0067B4B8
    mov.s $f24, $f0
    mov.s $f2, $f20
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    lwc1 $f1, 0x4(s3)
    mov.s $f13, $f24
    mfc1 s0, $f0
    jal func_0067B4B8
    neg.s $f12, $f1
    mov.s $f1, $f20
    daddu a0, s0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FEF70
    nop
    jal func_000FEFB0
    daddu a0, s0, zero
    beqz s2, L0010280C
    nop
    jal func_000FF060
    nop
    jal func_000FEDE0
    nop
    addiu a0, sp, 0xA0
    jal func_000FED50
    daddu a1, s2, zero
    lwc1 $f0, 0xA0(sp)
    lwc1 $f13, 0xA4(sp)
    jal func_0067B4B8
    neg.s $f12, $f0
    mov.s $f1, $f20
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FF050
    nop
    jal func_000FEF30
    daddu a0, s0, zero
    b L0010280C
    nop
L00102750:
    lwc1 $f0, 0x0(s2)
    mula.s $f1, $f1
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lwc1 $f12, 0x0(s2)
    lwc1 $f13, 0x8(s2)
    lwc1 $f20, -0x7EBC(gp)
    jal func_0067B4B8
    mov.s $f24, $f0
    mov.s $f2, $f20
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    lwc1 $f1, 0x4(s2)
    mov.s $f13, $f24
    mfc1 s0, $f0
    jal func_0067B4B8
    neg.s $f12, $f1
    mov.s $f1, $f20
    daddu a0, s0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FEF70
    nop
    jal func_000FEFB0
    daddu a0, s0, zero
    beqz s3, L0010280C
    nop
    jal func_000FF060
    nop
    jal func_000FEDE0
    nop
    addiu a0, sp, 0x90
    jal func_000FED50
    daddu a1, s3, zero
    lwc1 $f0, 0x90(sp)
    lwc1 $f13, 0x94(sp)
    jal func_0067B4B8
    neg.s $f12, $f0
    mov.s $f1, $f20
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FF050
    nop
    jal func_000FEF30
    daddu a0, s0, zero
L0010280C:
    mtc1 zero, $f2
    lui a0, 0x4780
    adda.s $f2, $f23
    lui v1, 0x43B4
    lwc1 $f2, 0x178(s4)
    lw v0, 0x170(s4)
    sub.s $f3, $f22, $f23
    cvt.s.w $f2, $f2
    mtc1 a0, $f1
    nop
    mul.s $f1, $f1, $f2
    mtc1 v1, $f0
    nop
    div.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    madd.s $f22, $f21, $f3
    bnez v0, L001028A8
    sll s1, s0, 1
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    sll v1, s0, 11
    srl a0, v0, 4
    mult a0, s1, a0
    lw v0, -0x7550(gp)
    subu v1, a0, v1
    srl s0, v1, 11
    jalr ra, v0
    daddu a0, s0, zero
    mul.s $f0, $f22, $f0
    lw v0, -0x7554(gp)
    daddu a0, s0, zero
    sw zero, 0xE4(sp)
    jalr ra, v0
    swc1 $f0, 0xE0(sp)
    mul.s $f0, $f22, $f0
    b L0010292C
    swc1 $f0, 0xE8(sp)
L001028A8:
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    sll s5, s0, 11
    srl v0, v0, 4
    mult v0, s1, v0
    subu v0, v0, s5
    jal func_00680488
    srl s0, v0, 11
    andi v1, v0, 0x7FFF
    srl v1, v1, 4
    lw v0, -0x7554(gp)
    mult v1, s1, v1
    subu v1, v1, s5
    srl s1, v1, 11
    jalr ra, v0
    daddu a0, s1, zero
    mul.s $f23, $f22, $f0
    lw v0, -0x7550(gp)
    jalr ra, v0
    daddu a0, s0, zero
    mul.s $f0, $f23, $f0
    lw v0, -0x7550(gp)
    daddu a0, s1, zero
    jalr ra, v0
    swc1 $f0, 0xE0(sp)
    mul.s $f0, $f22, $f0
    lw v0, -0x7554(gp)
    daddu a0, s0, zero
    jalr ra, v0
    swc1 $f0, 0xE4(sp)
    mul.s $f0, $f23, $f0
    swc1 $f0, 0xE8(sp)
L0010292C:
    addiu a0, sp, 0xF0
    jal func_000FED00
    addiu a1, sp, 0xE0
    jal func_000FF050
    nop
    jal func_000FEDA0
    addiu a0, sp, 0xF0
    lw v1, 0x184(s4)
    addiu v0, zero, 0x2
    beql v1, v0, L001029D4
    lwc1 $f2, 0xF0(sp)
    addiu v0, zero, 0x1
    beql v1, v0, L001029A4
    lwc1 $f0, 0x0(s2)
    beql v1, zero, L00102974
    lwc1 $f0, 0x0(s3)
    b L00102A38
    lwc1 $f1, 0xD8(sp)
L00102974:
    swc1 $f0, 0xD0(sp)
    lwc1 $f0, 0x4(s3)
    swc1 $f0, 0xD4(sp)
    lwc1 $f0, 0x8(s3)
    swc1 $f0, 0xD8(sp)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0xC0(sp)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0xC4(sp)
    lwc1 $f0, 0x8(s2)
    b L00102A34
    swc1 $f0, 0xC8(sp)
L001029A4:
    swc1 $f0, 0xD0(sp)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0xD4(sp)
    lwc1 $f0, 0x8(s2)
    swc1 $f0, 0xD8(sp)
    lwc1 $f0, 0x0(s3)
    swc1 $f0, 0xC0(sp)
    lwc1 $f0, 0x4(s3)
    swc1 $f0, 0xC4(sp)
    lwc1 $f0, 0x8(s3)
    b L00102A34
    swc1 $f0, 0xC8(sp)
L001029D4:
    addiu a0, sp, 0xD0
    lwc1 $f1, 0xF4(sp)
    daddu a1, a0, zero
    lwc1 $f0, 0xF8(sp)
    swc1 $f2, 0xD0(sp)
    swc1 $f1, 0xD4(sp)
    jal func_00517F30
    swc1 $f0, 0xD8(sp)
    lw v1, 0x174(s4)
    addiu v0, zero, 0x1
    bnel v1, v0, L00102A20
    lwc1 $f0, 0x0(s3)
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0xC0(sp)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0xC4(sp)
    lwc1 $f0, 0x8(s2)
    b L00102A34
    swc1 $f0, 0xC8(sp)
L00102A20:
    swc1 $f0, 0xC0(sp)
    lwc1 $f0, 0x4(s3)
    swc1 $f0, 0xC4(sp)
    lwc1 $f0, 0x8(s3)
    swc1 $f0, 0xC8(sp)
L00102A34:
    lwc1 $f1, 0xD8(sp)
L00102A38:
    lwc1 $f0, 0xD0(sp)
    mula.s $f1, $f1
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lwc1 $f12, 0xD0(sp)
    lwc1 $f13, 0xD8(sp)
    jal func_0067B4B8
    mov.s $f22, $f0
    lwc1 $f2, -0x7EBC(gp)
    lwc1 $f1, 0xD4(sp)
    mov.s $f13, $f22
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_0067B4B8
    neg.s $f12, $f1
    lwc1 $f1, -0x7EBC(gp)
    daddu a0, s0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FEF70
    nop
    jal func_000FEFB0
    daddu a0, s0, zero
    lwc1 $f0, 0x188(s4)
    lui v0, 0x4780
    mtc1 v0, $f2
    lui v0, 0x43B4
    cvt.s.w $f0, $f0
    mul.s $f0, $f2, $f0
    mtc1 v0, $f1
    nop
    div.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    lwc1 $f0, 0x18C(s4)
    cvt.s.w $f0, $f0
    mul.s $f0, $f2, $f0
    div.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    subu v0, v0, v1
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    mul.s $f0, $f21, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_00680488
    addu s0, v1, v0
    andi v0, v0, 0x7FFF
    sll s1, s0, 1
    srl v0, v0, 4
    sll s0, s0, 11
    mult v0, s1, v0
    subu v0, v0, s0
    jal func_00680488
    srl s2, v0, 11
    andi v1, v0, 0x7FFF
    srl v1, v1, 4
    lw v0, -0x7554(gp)
    mult v1, s1, v1
    subu v1, v1, s0
    srl s0, v1, 11
    jalr ra, v0
    daddu a0, s0, zero
    lw v0, -0x7550(gp)
    mov.s $f21, $f0
    jalr ra, v0
    daddu a0, s2, zero
    mul.s $f23, $f21, $f0
    lw v0, -0x7550(gp)
    jalr ra, v0
    daddu a0, s0, zero
    lw v0, -0x7554(gp)
    daddu a0, s2, zero
    jalr ra, v0
    mov.s $f22, $f0
    mul.s $f21, $f21, $f0
    mula.s $f21, $f21
    jal func_00516E00
    madd.s $f12, $f23, $f23
    mov.s $f13, $f21
    mov.s $f12, $f23
    jal func_0067B4B8
    mov.s $f21, $f0
    lwc1 $f1, -0x7EBC(gp)
    neg.s $f12, $f22
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_0067B4B8
    mov.s $f13, $f21
    lwc1 $f1, -0x7EBC(gp)
    daddu a0, s0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FEF70
    nop
    jal func_000FEFB0
    daddu a0, s0, zero
    jal func_000FF060
    nop
    jal func_000FEDE0
    nop
    addiu a0, sp, 0xB0
    jal func_000FED50
    addiu a1, sp, 0xC0
    jal func_000FF050
    nop
    lwc1 $f13, 0xB4(sp)
    jal func_0067B4B8
    lwc1 $f12, 0xB0(sp)
    mul.s $f0, $f20, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_000FEF30
    negu a0, v0
    lwc1 $f2, 0x194(s4)
    lui v0, 0x4780
    mtc1 v0, $f1
    lui v0, 0x43B4
    cvt.s.w $f2, $f2
    mul.s $f1, $f1, $f2
    mtc1 v0, $f0
    nop
    div.s $f0, $f1, $f0
    nop
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    srl v0, v0, 4
    mult v0, s0, v0
    srl v0, v0, 10
    jal func_000FEF70
    subu a0, v0, s0
    lwc1 $f2, 0x190(s4)
    lui v0, 0x4780
    mtc1 v0, $f1
    lui v0, 0x43B4
    cvt.s.w $f2, $f2
    mul.s $f1, $f1, $f2
    mtc1 v0, $f0
    nop
    div.s $f0, $f1, $f0
    nop
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    srl v0, v0, 4
    mult v0, s0, v0
    srl v0, v0, 10
    jal func_000FEF30
    subu a0, v0, s0
    jal func_00680488
    nop
    lwc1 $f3, 0x1A0(s4)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1A4(s4)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00102CEC
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00102D08
    cvt.s.w $f0, $f0
L00102CEC:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102D08:
    mul.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    jal func_00680488
    madd.s $f20, $f2, $f1
    lwc1 $f3, 0x198(s4)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x19C(s4)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00102D48
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00102D64
    cvt.s.w $f0, $f0
L00102D48:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102D64:
    mul.s $f1, $f1, $f0
    lui v0, 0x3F80
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    mov.s $f13, $f20
    mtc1 v0, $f12
    jal func_000FEED0
    madd.s $f14, $f2, $f1
    ld ra, 0x80(sp)
    lwc1 $f24, 0x10(sp)
    lq s5, 0x70(sp)
    lwc1 $f23, 0xC(sp)
    lq s4, 0x60(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

